#include <SD.h>
#include <ESP_I2S.h>

#include "sdCardHandler.hpp"
#include "mp3Decoder.hpp"

#define playlistDirectory "/Playlists/Top/"
#define forwardButton 3

File root;
File mp3Directory;
File mp3File;

void setup() 
{
    Serial.begin(115200);

    delay(5000);
    Serial.println("");
    Serial.println(F("+++ Setup."));

    ManageSDCard::initSDCard();
    Protocol::initDecoder();

    pinMode(forwardButton, INPUT_PULLDOWN);
    

    /*
    root = SD.open("/");
    delay(3000);
    Serial.println(F("-------------------------------------"));
    readFile(theFilename); 

    root.rewindDirectory();
    Serial.println(F("-------------------------------------"));
    ManageSDCard::readDirectory(root, 0); 
    root.close();
    */

    // preparing the directory and mp3 buffers
    delay(3000); 
    mp3Directory = SD.open(playlistDirectory , FILE_READ);
    if (!mp3Directory) {
            Serial.println("ERROR: Failed to open directory");
            return;
    }

}

bool foundSong = false;
unsigned long lastActionTime = 0;
const unsigned long COOLDOWN_MS = 2000;

void loop() {   

    // cirucmstantial setup
    if (!foundSong){
        delay(700);
        mp3File = mp3Directory.openNextFile();
        if (!mp3File) {
            Serial.println("ERROR: could not open File or directory");
            return;
        } 

        if (mp3File.isDirectory()) {
            Serial.print("ERROR: failed to open ");
            Serial.print(mp3File);
            Serial.println(" as an mp3");
            return;
        }

            foundSong = true;

            uint8_t buffer[512];
            size_t bytesRead = mp3File.read(buffer, sizeof(buffer));

            Protocol::parseID3(buffer);

            mp3File.seek(0);

            Protocol::copier->begin(*Protocol::multi, mp3File);
            return;
    }

    // button song skipping logic
    unsigned long currentmillis = millis();
    if (digitalRead(forwardButton) == HIGH && currentmillis - lastActionTime >= COOLDOWN_MS) {
        Serial.println("BUTTON PRESSED");
        lastActionTime = currentmillis;
        foundSong = false;
        Protocol::copier->end();
        mp3File.close();
        return;
    }   

    if (!Protocol::copier->copy()) {
        Serial.println("Playback finished.");
        foundSong = false;
        Protocol::copier->end();
        mp3File.close();
        return;
    }

}
