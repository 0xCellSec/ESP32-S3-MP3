#include "sdCardHandler.hpp"

File myFile;
bool sdCardInitiated;

namespace ManageSDCard {
    void initSDCard(){
        if(SD.begin(csPin)){
            Serial.println(F("SD card init"));
            sdCardInitiated = true;
            return;
        }

        sdCardInitiated = false;
        Serial.println(F("Error: SD card could not initiate"));
        int counter = 0;
        while (!SD.begin(csPin)) {
            Serial.print(".");
            if (counter == 30) {
            Serial.println("");
            counter = 0;
            }
            delay(500);
        }
        Serial.println(F("+ SD card initialized."));
        sdCardInitiated = true;
    }

    void readDirectory(File dir, int numTabs){
        while (true) {
            File entry = dir.openNextFile();
            if (!entry) {
                if (numTabs == 0) {
                    Serial.println(F("--------DONE--------"));
                    break;
                }
                break;
            }
            

            for (uint8_t iter = 0; iter < numTabs; iter++) {
                Serial.print('\t');
            }

            Serial.println(entry.name());
            if (entry.isDirectory()) {
                Serial.println("/");
                readDirectory(entry, numTabs + 1);
            }
            entry.close();
        }
    }

    void readFile(char* file) {
        if (!sdCardInitiated) {
            return;
        }

        Serial.print(F("reading file: "));
        Serial.println(file);
        File myFile = SD.open(file);
        while (myFile.available()) {
            Serial.print(myFile.read(), DEC);
        };

        Serial.println("\n--------DONE--------");
    }
}