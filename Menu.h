#ifndef Menu_h
#define Menu_h

#include <Arduino.h>
#include <SerialMenuCmd.h>


// ------ menu -------------
// callback funties voor menu in Master.ino

SerialMenuCmd CmdLine;

tMenuCmdTxt txt_Menu[] = "? - menu ------------------------";
void DisplayMenu(void);
tMenuCmdTxt txt_Status[] = "s - display status ";
void DisplayStatus(void);
tMenuCmdTxt txt_Update[] = "u - update status vanuit secties";
void UpdateStatus(void);
tMenuCmdTxt txt_Stop[] = "x - Stop baan";
void TestStop(void);
tMenuCmdTxt txt_Run[] = "r - run";
void Run(void);

tMenuCmdTxt txt_si[] = "i - Instellingen overzicht ------";
void SettingsOverzicht(void);
tMenuCmdTxt txt_s0[] = "0 - Wissel Wachttijd";
void SetWisselWachtTijd(void);
tMenuCmdTxt txt_s1[] = "1 - Station Wachttijd Max";
void SetStationMax(void);
tMenuCmdTxt txt_s2[] = "2 - Station Wachttijd Min";
void SetStationMin(void);
tMenuCmdTxt txt_s3[] = "3 - Baan Vertrek snelheid";
void SetBaanVertrek(void);
tMenuCmdTxt txt_s4[] = "4 - Baan Stop snelheid";
void SetBaanStop(void);
tMenuCmdTxt txt_s5[] = "5 - Baan Rij snelheid";
void SetBaanRij(void);
tMenuCmdTxt txt_s9[] = "9 - Opslaan instellingen -------";
void OpslaanInstellingen(void);

tMenuCmdTxt txt_Can[] = "c - test toggle canbus";
void ToggleCanDebug(void);
tMenuCmdTxt txt_testafl[] = "a - test led";
void TestLed(void);
tMenuCmdTxt txt_testopl[] = "o - test oplopend 50";
void TestOplopend(void);
tMenuCmdTxt txt_Wissel[] = "w - test wissel";
void TestWissel(void);

tMenuCmdTxt txt_Prompt[] = "-";

// menu structure
stMenuCmd menulist[] = {
  { txt_Menu, '?', DisplayMenu },
  { txt_Status, 's', DisplayStatus },
  { txt_Update, 'u', UpdateStatus },
  { txt_Run, 'r', Run },
  { txt_Stop, 'x', TestStop },
  { txt_si, 'i', SettingsOverzicht },
  { txt_s0, '0', SetWisselWachtTijd },
  { txt_s1, '1', SetStationMax },
  { txt_s2, '2', SetStationMin },
  { txt_s3, '3', SetBaanVertrek },
  { txt_s4, '4', SetBaanStop },
  { txt_s5, '5', SetBaanRij },
  { txt_Can, 'c', ToggleCanDebug },
  { txt_testafl, 'a', TestLed },
  { txt_testopl, 'o', TestOplopend },
  { txt_Wissel, 'w', TestWissel }
};

//KmenuCount contains the number of CmdLine
#define NoCmds sizeof(menulist) / sizeof(stMenuCmd)



#endif
