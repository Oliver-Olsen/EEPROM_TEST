#include <Arduino.h>
#include "dataCollection.h"

uint32_t counter = 0;
uint16_t currentSlot = 0;
uint32_t lastSavedCounter = 0;
// put function declarations here:
int myFunction(int, int);

void setup() {
  Serial.begin(115200);
  //clearEEPROM();
  initEEPROM(&counter, &currentSlot, &lastSavedCounter);
  delay(10000);
  Serial.print("Setup data read from EEPROM:  ");
  Serial.print(counter);
  Serial.print("\n");
  delay(5000);
}

void loop() {
  updateValue_EEPROM(&counter, &currentSlot, &lastSavedCounter);
  Serial.print("Loop data read from EEPROM:   ");
  Serial.print(counter);
  Serial.print("\n");
  Serial.print(currentSlot);
  Serial.print("\n");
  delay(100);
}

