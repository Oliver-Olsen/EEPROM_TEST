#include <Arduino.h>
#include <EEPROM.h>
#include "dataCollection.h"


/**
 * @brief Initializes the EEPROM and looks through it to find previously stored data in the EEPROM. Any data (largest number) will be saved.
 *
 * @param counter stores the currently biggest found number in the EEPROM
 * @param currentSlot Stores the current slot data was saved to
 * @param lastSavedCounter Stores the found stored data from the EEPROM
 */
void initEEPROM(uint32_t *counter, uint16_t *currentSlot, uint32_t *lastSavedCounter)
{
    EEPROM.begin(EEPROM_SIZE);

    // Runs through the EEPROM and finds the previously largest stored number and saves it
    for (int i = 0; i < NUM_SLOTS; i++)
    {
        uint32_t value;
        EEPROM.get(i * COUNTER_SIZE, value);
        if (value != 0xFFFFFFFF && value > *counter)
        {
            *counter = value;
            *currentSlot = i;
        }
    }

    *lastSavedCounter = *counter;
}



/**
 * @brief Saves the current counter to the EEPROM
 *
 * @param counter Determins if enough wash cycles have been completed to update EEPROM
 * @param currentSlot Current slot data is saved to
 * @param lastSavedCounter Last savet data (amount of washes)
 */
void updateValue_EEPROM(uint32_t *counter, uint16_t *currentSlot, uint32_t *lastSavedCounter)
{
    (*counter)++;
    if (*counter - *lastSavedCounter >= SAVE_INTERVAL)
    {
        *currentSlot = (*currentSlot + 1) % NUM_SLOTS;
        EEPROM.put(*currentSlot * COUNTER_SIZE, *counter);
        EEPROM.commit();
        *lastSavedCounter = *counter;
    }
}



void clearEEPROM() {
    EEPROM.begin(EEPROM_SIZE);

    for (int i = 0; i < EEPROM_SIZE; i++) {
        EEPROM.write(i, 0);  // Set each byte to 0
    }

    EEPROM.commit();  // Actually write to flash
    EEPROM.end();
}