#include <Arduino.h>

#define DEBOUNCE_TIMEOUT_MS 10
#define AAN 1
#define UIT 0

class psButton {
private:
  uint8_t _pin;
  uint8_t _lastPinState;
  uint8_t _checkval;
  unsigned long _lastDebounceTime = 0;
public:
  psButton(uint8_t aPin, bool aInternPullup);

  uint8_t id;
  uint8_t state;

  bool isChanged();
  void setPin(uint8_t aPin, bool aInternPullup);
};