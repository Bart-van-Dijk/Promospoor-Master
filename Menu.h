#include <Arduino.h>
#include <SerialMenuCmd.h>

// ------ menu -------------
SerialMenuCmd CmdLine;

//tMenuCmdTxt txt_DisplayMenu[] = "? - Weergeven menu";
tMenuCmdTxt txt_Status[] = "s - display status ";
tMenuCmdTxt txt_Can[] = "c - toggle can bus berichten";
tMenuCmdTxt txt_Update[] = "u - update status vanuit secties";
tMenuCmdTxt txt_testafl[] = "a - test led";
tMenuCmdTxt txt_testopl[] = "o - test oplopend 50";
tMenuCmdTxt txt_Stop[] = "x - Stop baan";
tMenuCmdTxt txt_Wissel[] = "w - test wissel";
tMenuCmdTxt txt_Run[] = "r - run";
tMenuCmdTxt txt_Menu[] = "? - menu";
tMenuCmdTxt txt_Prompt[] = "-";

// callback funties voor menu
void DisplayStatus(void);
void DisplayMenu(void);
void ToggleCanDebug(void);
void UpdateStatus(void);
void TestLed(void);
void TestOplopend(void);
void TestStop(void);
void TestWissel(void);
void Run(void);

// menu structure
stMenuCmd menulist[] = {
  { txt_Status, 's', DisplayStatus },
  { txt_Can, 'c', ToggleCanDebug },
  { txt_Update, 'u', UpdateStatus },
  { txt_testafl, 'a', TestLed },
  { txt_testopl, 'o', TestOplopend },
  { txt_Wissel, 'w', TestWissel },
  { txt_Run, 'r', Run },
  { txt_Stop, 'x', TestStop },
  { txt_Menu, '?', DisplayMenu }
};

//KmenuCount contains the number of CmdLine
#define NoCmds sizeof(menulist) / sizeof(stMenuCmd)
