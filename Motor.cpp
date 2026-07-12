#include <Arduino.h>
#include "Motor.h"


motorDriver::motorDriver(uint8_t pinA, uint8_t pinB, uint8_t pinPwm, uint8_t pinStBy){
  _pinA = pinA;
  _pinB = pinB;
  _pinPwm = pinPwm;
  _pinStBy = pinStBy;

  direction = MOTOR_OPLOPEND;
  currentSpeed = 0;
  targetSpeed = 0;

  pinMode(_pinA, OUTPUT);
  pinMode(_pinB, OUTPUT);
  pinMode(_pinPwm, OUTPUT);
  pinMode(_pinStBy, OUTPUT);

  // stby pin moet hoog zijn om motor aan te sturen
  analogWrite(_pinPwm, 0); 
  digitalWrite(_pinA, 0);
  digitalWrite(_pinB, 0);     
  digitalWrite(_pinStBy, 1);
}

void motorDriver::init(uint8_t accelerateStep, uint8_t breakStep, unsigned long interval, uint8_t minPwm, uint8_t maxPwm){
  _accelerateStep = accelerateStep;
  _breakStep = breakStep;
  _intervalMillis = interval;
  _maxPwm = maxPwm;
  _minPwm = minPwm;
}

void motorDriver::onUpdate(void (*callback)(uint8_t)){
  _onUpdate = callback;
}
  
void motorDriver::stop(){
  currentSpeed = 0;
  targetSpeed = 0;
  analogWrite(_pinPwm, 0);
}

void motorDriver::update(){
  if(currentSpeed != targetSpeed){
    unsigned long cMills = millis();

    if(cMills > _lastMillis + _intervalMillis){
      if(currentSpeed > targetSpeed){
        // snelheid te hoog, afremmen
        currentSpeed -= _breakStep;

        if(currentSpeed < targetSpeed){
          currentSpeed = targetSpeed;
        }

        if(currentSpeed < 0){
          currentSpeed = 0;
        }
      } else {
        // snelheid te laag, optrekken
        currentSpeed += _accelerateStep;

        if(currentSpeed > targetSpeed){
          currentSpeed = targetSpeed;
        }

        if(currentSpeed > 100){
          currentSpeed = 100;
        }
      }

      long pwm = map(currentSpeed, 0, 100, _minPwm, _maxPwm);
      analogWrite(_pinPwm, pwm);
      _lastMillis = millis();
      _onUpdate(currentSpeed);
    }
    if(targetSpeed == 0)
    {
      currentSpeed = 0;
      analogWrite(_pinPwm, 0);
      _onUpdate(currentSpeed);      
    }
  } 
}

void motorDriver::setdirection(uint8_t aDir){
  if(aDir == MOTOR_OPLOPEND){
    digitalWrite(_pinA, HIGH);
    digitalWrite(_pinB, LOW);       
  } else {
    digitalWrite(_pinA, LOW);
    digitalWrite(_pinB, HIGH);   
  }
  direction = aDir;
}

void motorDriver::speed(uint8_t aNewspeedPerc){
  if(aNewspeedPerc != targetSpeed){
    targetSpeed = aNewspeedPerc;
    _lastMillis = millis();
  }
}



