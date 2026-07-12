#include <Arduino.h>

#ifndef Instellingen_h
#define Instellingen_h

// Baan instellingen ---------------------------------------------------------------------
// default waardes (worden oveschreven vanuit EEPROM)

struct settings {
  // wachttijd 
  unsigned long WisselWachtMs      = 2000;
  unsigned long StationWachtMaxMs  = 10000;
  unsigned long StationWachtMinMs  = 2000;

  // snelheden van de baan
  uint8_t BaanSnelheidVertrek = 25;
  uint8_t BaanSnelheidStop    = 5;
  uint8_t BaanSnelheidRijden  = 50; 
};

#define MOTORREMSTAP        2     // met hoeveel gaat de snelheid omlaag per interval bij afremmen
#define MOTOROPTREKSTAP     2     // met hoeveel gaat de snelheid omhoog per interval bij optrekken
#define MOTORSTAPINTERVALMS 100   // interval tussen checks om snelheid te veranderen
#define MOTORPWMMIN         20    // minimale pwm instelling, lager beweegt de lock niet
#define MOTORPWMMAX         255   // maximale pwm instelling (max 255)

// EEPROM Address instellingen
#define ADDR_SETTINGS 0


// Einde baan instellingen -----------------------------------------------------------------

// status of blok, sensor, button of wissel
#define AAN 1
#define UIT 0

// status van wissel
#define RECHTDOOR 0
#define AFSLAAN 1

// richting motor
#define OPLOPEND    1   // rij in de richting van de hogere blokken
#define AFLOPEND    2   // rij in de richting van de lagere blokken

// aantal aansluitingen
#define SENSORCOUNT 12
#define SECTIECOUNT 2
#define INPUTCOUNT 9
#define BLOKCOUNT 4
#define WISSELCOUNT 2

// baan statussen
#define BAAN_UIT 0
#define BAAN_RIJDEN 1
#define BAAN_WACHTOPWISSEL 2
#define BAAN_WACHTOPSTATION 3



// Baan instellingen
struct blok {
  uint8_t sectie;
  uint8_t id;
  uint8_t* sensor;
  uint8_t vanblok;
  uint8_t wissel0;
  uint8_t wissel1;
  uint8_t richting;
};

struct wissel {
  uint8_t sectie;
  uint8_t id;
  uint8_t* sensor;  
};
// SENSOR = AAN, wissel staat rechtdoor

uint8_t b_sensors[SENSORCOUNT] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
uint8_t nc = 0;

uint8_t* b_sectieinputs[SECTIECOUNT][INPUTCOUNT] = {
  { &b_sensors[1], &b_sensors[0], &b_sensors[2], &nc, &nc, &nc, &nc, &b_sensors[6], &b_sensors[7] },
  { &b_sensors[5], &b_sensors[4], &b_sensors[3], &nc, &nc, &nc, &nc, &b_sensors[8], &b_sensors[9] }
};

blok b_blokken[BLOKCOUNT] = {
  { 1, 1, &b_sensors[0], 3, AFSLAAN, RECHTDOOR, AFLOPEND },
  { 1, 0, &b_sensors[1], 2, RECHTDOOR, AFSLAAN, AFLOPEND },
  { 2, 2, &b_sensors[4], 0, AFSLAAN, AFSLAAN, OPLOPEND },
  { 2, 3, &b_sensors[5], 1, RECHTDOOR, RECHTDOOR, OPLOPEND }
};

wissel b_wissels[WISSELCOUNT] = {
  { 1, 3, &b_sensors[6] },
  { 2, 0, &b_sensors[8] }
};




// Pinnen NANO versie 1 ----------------------------------------------------

// #define	PIN_RX 0	// niet gebruiken, voor serial monitor
// #define  PIN_TX 1	//  niet gebruiken, voor serial monitor
// #define	PIN_CAN_INT 2	// CAN INT pin
// #define  3	// PWM
#define PIN_LED_1	4
#define	PIN_LED_2 5 // PWM
#define PIN_MOTOR_STANDBY 6  // PWM
#define PIN_MOTOR_A_1 7
#define PIN_MOTOR_A_2 8
#define PIN_MOTOR_A_PWM  9  // PWM

// #define PIN_CAN_CS 10	// SPI SS - CAN CS
// #define PIN_CAN_SI 11	// SPI MOSI - CAN SI
// #define PIN_CAN_SO 12	// SPI MISO - CAN SO
// #define	PIN_CAN_SCK 13 // SPI SCK - CAN SCK

#define PIN_CURRENT_SENSOR A0  // D14
// #define	A1 // D15
#define PIN_BUTTON_1 A2 // D16
#define PIN_BUTTON_2 A3 // D17
#define PIN_SDA	A4
#define PIN_SCL	A5
// #define  A6  // alleen analoog
// #define5 A7  // alleen analoog

/*
* CAN berichten 
* 
* packet id = doel van het bericht
* 
* inhoud bytes: 
* 0 = bron van het bericht
* 1 = soort bericht
* 2 = id van de sensor / relais op de sectie
* 3 = waarde, 0 = uit, 1 = aan
*/
#define CAN_MASTER_ID 0
#define BERICHT_SOORT_STATUS 1
#define BERICHT_SOORT_SENSOR 2
#define BERICHT_SOORT_OUTPUT 3


#endif
