#ifndef DATACOLLECTION_H
#define DATACOLLECTION_H

#define EEPROM_SIZE     512                             // Numer of bytes in EEPROM
#define COUNTER_SIZE    sizeof(uint32_t)                // 4 Bytes
#define NUM_SLOTS       (EEPROM_SIZE / COUNTER_SIZE)    // 32 bit counter. (EEPROM slot into zones of 4 bytes = 32 bits) Gives 128 slots/zones of 32 bits
#define SAVE_INTERVAL   1                               // Determins how often the EEPROM is updated (DIVISOR OF 128 (number of slots))

void initEEPROM(uint32_t *counter, uint16_t *currentSlot, uint32_t *lastSavedCounter);

void updateValue_EEPROM(uint32_t *counter, uint16_t *currentSlot, uint32_t *lastSavedCounter);

void clearEEPROM();
#endif // DATACOLLECTION_H
