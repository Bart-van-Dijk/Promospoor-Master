/*
  Simple motor controller class voor TB6612FNG motor driver

  Snelheid wordt altijd gezet met een getal van 0 tot 100.
  Deze waarde wordt gemapt naar de minPwm en maxPwn waardes, 
  waarbij minPwm (0-255) moet worden ingesteld als de waarde waarbij de trein begint te rijden
  maxPwm (0-255) is de maximum sneldheid van de trein 
  maxPwm moet groter zijn dan minPwm

*/
#ifndef Motor_h
#define Motor_h

#include <Arduino.h>

// richting motor
#define MOTOR_OPLOPEND    1   // rij in de richting van de hogere blokken
#define MOTOR_AFLOPEND    2   // rij in de richting van de lagere blokken


class motorDriver {
private:
  uint8_t _pinA;
  uint8_t _pinB;
  uint8_t _pinPwm;
  uint8_t _pinStBy;

  uint8_t _maxPwm;
  uint8_t _minPwm;
  uint8_t _accelerateStep;
  uint8_t _breakStep;

  unsigned long _intervalMillis;
  unsigned long _lastMillis;

 
  void (*_onUpdate)(uint8_t);

public:
  motorDriver(uint8_t pinA, uint8_t pinB, uint8_t pinPwm, uint8_t pinStBy);

  void init(uint8_t accelerateStep, uint8_t breakStep, unsigned long interval, uint8_t minPwm, uint8_t maxPwm);

  int targetSpeed;
  int currentSpeed;
  int direction;
  
  void onUpdate(void(*callback)(uint8_t));
  void update();

  void stop();
  void speed(uint8_t aNewspeedPerc); // speed loopt van 0 tot 100 %
  void setdirection(uint8_t aDir);
};

#endif