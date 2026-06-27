#include <Arduino.h>
#include "Buttons.h"

psButton::psButton(uint8_t aPin, bool aInternPullup) {
  _pin = aPin;

  if (aInternPullup) {
    pinMode(_pin, INPUT_PULLUP);
    _checkval = LOW;
  } else {
    pinMode(_pin, INPUT);
    _checkval = HIGH;
  }
  state = UIT;
  _lastPinState = _checkval;
}

void psButton::setPin(uint8_t aPin, bool aInternPullup) {
  _pin = aPin;

  if (aInternPullup) {
    pinMode(_pin, INPUT_PULLUP);
    _checkval = LOW;
  } else {
    pinMode(_pin, INPUT);
    _checkval = HIGH;
  }  
}

bool psButton::isChanged() {
  uint8_t pinState;
  uint8_t newState;

  pinState = digitalRead(_pin);

  if (pinState != _lastPinState) {
    _lastDebounceTime = millis();
  }
  _lastPinState = pinState;

  if ((millis() - _lastDebounceTime) > DEBOUNCE_TIMEOUT_MS) {
    if (pinState == _checkval) {
      newState = AAN;
    } else {
      newState = UIT;
    }

    if (state != newState) {
      state = newState;
      return true;
    } else {
      return false;
    }
  } else {
    return false;
  }
}