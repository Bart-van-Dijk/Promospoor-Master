/**
* Test pendelbaan master
* 
*/

// libraries
#include <SerialMenuCmd.h>
#include <CAN.h>
#include <U8x8lib.h>
#include <Wire.h>
#include <EEPROM.h>
#include "Instellingen.h"
#include "Menu.h"
#include "Motor.h"
#include "Buttons.h"

// instellingen
settings set;

// motor
motorDriver Motor(PIN_MOTOR_A_1, PIN_MOTOR_A_2, PIN_MOTOR_A_PWM, PIN_MOTOR_STANDBY);

// oled scherm
U8X8_SH1106_128X64_NONAME_HW_I2C Screen(/* reset=*/U8X8_PIN_NONE);

// geef debug meldingen van de verschillende systemen
bool canBusShow = false;
bool motorShow = false;

// lables opnieuw tekenen?
bool heeftMelding = false;

// is er een update gekomen vanaf de canbus
bool canBusUpdate = false;

// functie templates voor platform io
void onReceive(int packetSize);
void onMotorUpdate(uint8_t aSpeed);

// baan variabelen
uint8_t baan_status = BAAN_UIT;
uint8_t baan_doelblok = 0;
unsigned long baan_lasttime = 0;
unsigned long baan_wachttijd = set.StationWachtMinMs;

psButton Button1(PIN_BUTTON_1, true);
psButton Button2(PIN_BUTTON_2, true);


void setup() {
  Serial.begin(115200);

  Screen.begin();
  Screen.setFlipMode(1);

  screen_melding("   Starten...");

  // PWM frequentie heel hoog gezet (kan bij dit script alleen pin 9)
  setPWMPrescaler(PIN_MOTOR_A_PWM, 1);

  // start the CAN bus at 50 kbps
  if (!CAN.begin(50E3)) {
    screen_melding("CAN failed");    
    Serial.println(F("CAN failed"));
  }
  CAN.onReceive(onReceive);

  // start serial menu
  if (CmdLine.begin(menulist, NoCmds, txt_Prompt) == false) {
    Serial.println(F("Menu fout"));
  }

  // instellingen laden uit EEPROM
  LaadInstellingen();

  // initieer motor
  Motor.init(MOTOROPTREKSTAP, MOTORREMSTAP, MOTORSTAPINTERVALMS, MOTORPWMMIN, MOTORPWMMAX);
  Motor.onUpdate(onMotorUpdate);

  Serial.println("");
  Serial.println("Master v2");

  // willekeurige start voor random wachtijd
  randomSeed(analogRead(A7));

  // geef de secties tijd om op te starten
  delay(3000);

  // scherm labels vast erop zetten.
  screen_labels();
  
  canBusUpdate = false;
  baan_vraagStatusVanSecties();

  // laat het menu zien
  CmdLine.ShowMenu();
  CmdLine.giveCmdPrompt();
}

void loop() {
  uint8_t CmdCode;
  int val;

  Motor.update();
  baan_update();

  if (canBusUpdate) {
    screen_update();
    canBusUpdate = false;
  }

  check_buttons();

  // menu keuze
  CmdCode = CmdLine.UserRequest();
  if (CmdCode != 0) {
    CmdLine.ExeCommand(CmdCode);
  }
}

void check_buttons() {
  if (Button1.isChanged()) {
    if(Button1.state == AAN)
    {
      if(baan_status == BAAN_UIT)
      {
        baan_start();
      }
    }
  }
  if (Button2.isChanged()) {
    if(Button2.state == AAN)
    {
      if(baan_status != BAAN_UIT)
      {
        baan_stop();
      }
    }
  }
};

void screen_melding(char *melding)
{
  Screen.setFont(u8x8_font_amstrad_cpc_extended_f);
  Screen.clear();  
  Screen.drawString(0, 3, melding);
  heeftMelding = true;
}

void screen_labels() {
  Screen.setFont(u8x8_font_amstrad_cpc_extended_f);
  Screen.clear();
  Screen.inverse();
  Screen.println(F("  Test pendel "));
  Screen.noInverse();

  Screen.setCursor(0, 2);
  Screen.print(F("Status: "));

  Screen.setCursor(0, 4);
  Screen.print(F("Snelheid: "));

  Screen.setCursor(0, 5);
  Screen.print(F("Richting: "));
  heeftMelding = false;
}

void screen_update() {
  if(heeftMelding){
    screen_labels();
  }

  Screen.setCursor(8, 2);
  switch (baan_status) {
    case BAAN_UIT:
      Screen.print(F("uit    "));
      break;
    case BAAN_RIJDEN:
      Screen.print(F("rijden "));
      break;
    case BAAN_WACHTOPWISSEL:
      Screen.print(F("wissel "));
      break;
    case BAAN_WACHTOPSTATION:
      Screen.print(F("station"));
      break;
  }
  Screen.setCursor(10, 4);
  Screen.print(F("  "));
  Screen.setCursor(10, 4);
  Screen.print(Motor.currentSpeed);

  Screen.setCursor(10, 5);
  if (Motor.direction == OPLOPEND) {
    Screen.print(F("--->"));
  } else {
    Screen.print(F("<---"));
  }

  for (int i = 0; i < BLOKCOUNT; i++) {
    Screen.setCursor(4 + (i * 2), 7);
    Screen.write(158 - *b_blokken[i].sensor);
  }
}

// Baan functies -----------------------------------------------------------------

void baan_update() {
  switch (baan_status) {
    case BAAN_WACHTOPWISSEL:
      if ((millis() - baan_lasttime) > set.WisselWachtMs) {
        baan_status = BAAN_RIJDEN;
        Motor.speed(set.BaanSnelheidVertrek);
        screen_update();
      };
      break;
    case BAAN_WACHTOPSTATION:
      if ((millis() - baan_lasttime) > baan_wachttijd) {
        baan_start();
        screen_update();
      };
      break;
    case BAAN_RIJDEN:
      // check op sensors
      if (Motor.direction == OPLOPEND) {
        if (b_sensors[2] == AAN) {
            Motor.speed(set.BaanSnelheidRijden);
        }
        if (b_sensors[3] == AAN) {
            Motor.speed(set.BaanSnelheidStop);
        }
      } else {
        if (b_sensors[3] == AAN) {
            Motor.speed(set.BaanSnelheidRijden);
        }
        if (b_sensors[2] == AAN) {
            Motor.speed(set.BaanSnelheidStop);
        }
      }
      if (*b_blokken[baan_doelblok].sensor == AAN) {
        Motor.stop();
        baan_status = BAAN_WACHTOPSTATION;
        baan_wachttijd = random(set.StationWachtMinMs, set.StationWachtMaxMs);
        baan_lasttime = millis();
        screen_update();
      }
      break;
    default:
      // doe niks
      break;
  }
}

void baan_start() {
  // zet blokken uit
  for (int i = 0; i < BLOKCOUNT; i++) {
    baan_setBlok(i, UIT);
  }
  // check op aantal lege blokken!

  baan_doelblok = baan_vindLeegblok();

  if (baan_doelblok < BLOKCOUNT) {
    baan_setBlok(baan_doelblok, AAN);
    baan_setBlok(b_blokken[baan_doelblok].vanblok, AAN);
    baan_setWissel(0, b_blokken[baan_doelblok].wissel0);
    baan_setWissel(1, b_blokken[baan_doelblok].wissel1);

    Motor.setdirection(b_blokken[baan_doelblok].richting);

    // start timer voor omzetten wissel
    baan_status = BAAN_WACHTOPWISSEL;
    baan_lasttime = millis();
    screen_update();
  } else {
    baan_status = BAAN_UIT;
    // melding op screen tonen
    Serial.println(F("Geen leeg blok gevonden!"));
    screen_melding(" geen leeg blok! ");
  }
};

void baan_stop() {
  Motor.stop();
  baan_status = BAAN_UIT;
  screen_update();
}

int baan_vindLeegblok() {
  int r;
  r = 99;
  // TODO aanpassen, check op meer leeg

  for (int i = 0; i < BLOKCOUNT; i++) {
    if (*b_blokken[i].sensor == 0) {
      r = i;
      break;
    }
  }
  return r;
}

void baan_setBlok(uint8_t aIndex, uint8_t aWaarde) {
  CAN.beginPacket(b_blokken[aIndex].sectie);
  CAN.write(CAN_MASTER_ID);
  CAN.write(BERICHT_SOORT_OUTPUT);
  CAN.write(b_blokken[aIndex].id);
  CAN.write(aWaarde);
  CAN.endPacket();
}

void baan_setWissel(uint8_t aIndex, uint8_t aWaarde) {
  CAN.beginPacket(b_wissels[aIndex].sectie);
  CAN.write(CAN_MASTER_ID);
  CAN.write(BERICHT_SOORT_OUTPUT);
  CAN.write(b_wissels[aIndex].id);
  CAN.write(aWaarde);
  CAN.endPacket();
}

void baan_setInputWaarde(uint8_t aSectie, uint8_t aSensorId, uint8_t aWaarde) {
  *b_sectieinputs[aSectie][aSensorId] = aWaarde;
}

void baan_vraagStatusVanSecties() {
  for (int i = 1; i <= SECTIECOUNT; i++) {
    CAN.beginPacket(i);
    CAN.write(CAN_MASTER_ID);
    CAN.write(BERICHT_SOORT_STATUS);
    CAN.endPacket();
  }
}

// Interrupts / meldingen --------------------------------------------------------
void onMotorUpdate(uint8_t aSpeed) {
  if (motorShow) {
    if (Motor.direction == OPLOPEND) {
      Serial.print("Oplopend ");
    } else {
      Serial.print("Aflopend ");
    };
    Serial.print(F("Snelheid "));
    Serial.println(aSpeed);
  };
  screen_update();
}

void onReceive(int packetSize) {
  long packetid = CAN.packetId();
  uint8_t sourceid;
  uint8_t soort;
  uint8_t id;
  uint8_t waarde;

  sourceid = CAN.read();
  // lees alleen packets voor mij
  if (packetid == CAN_MASTER_ID) {
    soort = CAN.read();

    if (soort == BERICHT_SOORT_SENSOR) {
      id = CAN.read();
      waarde = CAN.read();

      if (canBusShow) {
        Serial.print(F(" source "));
        Serial.print(sourceid);
        Serial.print(F(" id "));
        Serial.print(id);
        Serial.print(F(" waarde "));
        Serial.print(waarde);
        Serial.println(F("."));
      };
      if (sourceid > 0 && sourceid <= SECTIECOUNT) {
        *b_sectieinputs[sourceid - 1][id] = waarde;
        canBusUpdate = true;
      } else {
        Serial.print(F("! ongeldige sectie id: "));
        Serial.println(sourceid);
      };
    };
  };
}

// Menu functies -----------------------------------------------------------------

void Run(void) {
  baan_start();
  CmdLine.giveCmdPrompt();
}

void UpdateStatus(void) {
  baan_vraagStatusVanSecties();
  CmdLine.giveCmdPrompt();
}

void DisplayMenu(void) {
  CmdLine.ShowMenu();
  CmdLine.giveCmdPrompt();
}

void DisplayStatus(void) {
  Serial.println(F(""));
  Serial.println(F("Sensors --------"));
  for (int i = 0; i < SENSORCOUNT; i++) {
    Serial.print(b_sensors[i]);
    Serial.print(F(" - "));
  };
  Serial.println(F(""));

  Serial.println(F("Blokken --------"));
  for (int i = 0; i < BLOKCOUNT; i++) {
    Serial.print(*b_blokken[i].sensor);
    Serial.print(F(" - "));
  };
  Serial.println(F(""));

  CmdLine.giveCmdPrompt();
}

void ToggleCanDebug(void) {
  canBusShow = !canBusShow;
  CmdLine.ShowMenu();
  CmdLine.giveCmdPrompt();
}

void TestLed(void) {
  digitalWrite(PIN_LED_1, HIGH);
  delay(1000);
  digitalWrite(PIN_LED_1, LOW);
  digitalWrite(PIN_LED_2, HIGH);
}

void TestOplopend(void) {
  Motor.setdirection(OPLOPEND);
  Motor.speed(30);
}

void TestStop(void) {
  baan_stop();
  CmdLine.giveCmdPrompt();
}

void TestWissel(void) {
  String aValue = "Enter wissel (0/1) ";
  uint8_t wissel = 0;

  if (CmdLine.getStrValue(aValue) == false) {
    Serial.println(F(""));
    Serial.println(F("Entry failure"));
  } else {
    wissel = atoi(aValue.c_str());
    baan_setWissel(wissel, AFSLAAN);
    delay(5000);
    baan_setWissel(wissel, RECHTDOOR);
  }
}

void SettingsOverzicht(void) {
  Serial.println(F(""));
  Serial.println(F("Baan instellingen----"));
  Serial.print(F("0 - Wissel wacht tijd (Ms)      : "));
  Serial.println(set.WisselWachtMs);
  Serial.print(F("1 - Station wacht tijd Max (Ms)  : "));
  Serial.println(set.StationWachtMaxMs);
  Serial.print(F("2 - Station wacht tijd Min (Ms)  : "));
  Serial.println(set.StationWachtMinMs);
  Serial.println(F(""));
  Serial.print(F("3 - Baan vertrek snelheid %      : "));
  Serial.println(set.BaanSnelheidVertrek);
  Serial.print(F("4 - Baan stop snelheid %         : "));
  Serial.println(set.BaanSnelheidStop);
  Serial.print(F("5 - Baan rij snelheid %          : "));
  Serial.println(set.BaanSnelheidRijden);
  Serial.println(F(""));
  Serial.println(F("S - Opslaan settings naar EEPROM"));
  CmdLine.giveCmdPrompt();
};

void SetWisselWachtTijd(void)
{
  String aValue = "Set wissel wacht tijd ";

  if (CmdLine.getStrValue(aValue) == false) {
    Serial.println(F(""));
    Serial.println(F("Entry failure"));
  } else {
    set.WisselWachtMs = atoi(aValue.c_str());
  }  
  CmdLine.giveCmdPrompt();
}

void SetStationMax(void)
{
  String aValue = "Set max station wachttijd in Ms ";

  if (CmdLine.getStrValue(aValue) == false) {
    Serial.println(F(""));
    Serial.println(F("Entry failure"));
  } else {
    set.StationWachtMaxMs = atoi(aValue.c_str());
  }  
  CmdLine.giveCmdPrompt();
}

void SetStationMin(void)
{
  String aValue = "Set min station wachttijd in Ms ";

  if (CmdLine.getStrValue(aValue) == false) {
    Serial.println(F(""));
    Serial.println(F("Entry failure"));
  } else {
    set.StationWachtMinMs = atoi(aValue.c_str());
  }  
  CmdLine.giveCmdPrompt();
}

void SetBaanVertrek(void){
  String aValue = "Set baan vertrek snelheid % ";

  if (CmdLine.getStrValue(aValue) == false) {
    Serial.println(F(""));
    Serial.println(F("Entry failure"));
  } else {
    set.BaanSnelheidVertrek = atoi(aValue.c_str());
  }  
  CmdLine.giveCmdPrompt();
}

void SetBaanStop(void){
  String aValue = "Set baan stop snelheid % ";

  if (CmdLine.getStrValue(aValue) == false) {
    Serial.println(F(""));
    Serial.println(F("Entry failure"));
  } else {
    set.BaanSnelheidStop = atoi(aValue.c_str());
  }  
  CmdLine.giveCmdPrompt();
}

void SetBaanRij(void){
  String aValue = "Set baan rij snelheid % ";

  if (CmdLine.getStrValue(aValue) == false) {
    Serial.println(F(""));
    Serial.println(F("Entry failure"));
  } else {
    set.BaanSnelheidRijden = atoi(aValue.c_str());
  }  
  CmdLine.giveCmdPrompt();
}

void LaadInstellingen(void){
   EEPROM.get(ADDR_SETTINGS, set); 
}

void OpslaanInstellingen(void){
  EEPROM.put(ADDR_SETTINGS, set);
  Serial.println(F("Instellingen opgeslagen"));
  CmdLine.giveCmdPrompt();
};
// ---------------

//Atmega 328p (Arduino Uno, Nano)
// Frequencies
// 5, 6   Timer0  62500 Hz
// 9, 10   Timer1  31250 Hz
// 3, 11   Timer2  31250 Hz

// Prescalers
// 5, 6   Timer0  1 8 64 256 1024
// 9, 10   Timer1  1 8 64 256 1024
// 3, 11   Timer2  1 8 32 64 128 256 1024

// Default values
// 5, 6   Timer0 64  977Hz
// 9, 10   Timer1 64  490Hz
// 3, 11   Timer2 64  490Hz

// Consequences
// 5, 6   Timer0  delay() and millis()
// 9, 10   Timer1  Servo library
// 3, 11   Timer2

void setPWMPrescaler(uint8_t pin, uint16_t prescale) {

  byte mode;

  if (pin == 5 || pin == 6 || pin == 9 || pin == 10) {
    switch (prescale) {
      case 1: mode = 0b001; break;
      case 8: mode = 0b010; break;
      case 64: mode = 0b011; break;
      case 256: mode = 0b100; break;
      case 1024: mode = 0b101; break;
      default: return;
    }

  } else if (pin == 3 || pin == 11) {
    switch (prescale) {
      case 1: mode = 0b001; break;
      case 8: mode = 0b010; break;
      case 32: mode = 0b011; break;
      case 64: mode = 0b100; break;
      case 128: mode = 0b101; break;
      case 256: mode = 0b110; break;
      case 1024: mode = 0b111; break;
      default: return;
    }
  }

  if (pin == 5 || pin == 6) {
    TCCR0B = TCCR0B & 0b11111000 | mode;
  } else if (pin == 9 || pin == 10) {
    TCCR1B = TCCR1B & 0b11111000 | mode;
  } else if (pin == 3 || pin == 11) {
    TCCR2B = TCCR2B & 0b11111000 | mode;
  }
}
