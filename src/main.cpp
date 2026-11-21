#include <SPI.h>
#include <SD.h>
#include <ESP_I2S.h>

#include "sdCardHandler.hpp"
#include "AudioTools.h"
#define playlistDirectory 
#define forwardButton 3

File root;
#define DIN 7
#define BCK 5
#define LCK 6
// -------- START decoder inits --------
#include "AudioTools/AudioCodecs/CodecMP3Helix.h"

I2SStream i2s;
EncodedAudioStream decoder(&i2s, new MP3DecoderHelix());
MetaDataOutput metadata;
MultiOutput multi;
StreamCopy copier;

File mp3Directory;
File mp3File;


void printMetaData(MetaDataType type, const char* str, int len) {
    Serial.print(toStr(type));
    Serial.print(": ");
    Serial.write(str, len);
    Serial.println();
}

void setup() 
{
    Serial.begin(115200);

    delay(5000);
    Serial.println("");
    Serial.println(F("+++ Setup."));

    ManageSDCard::initSDCard();

    pinMode(forwardButton, INPUT_PULLDOWN);


    // setup i2s
    auto config = i2s.defaultConfig(TX_MODE);

    config.pin_bck = BCK;
    config.pin_ws = LCK;
    config.pin_data = DIN;

    config.sample_rate = 44100;
    config.bits_per_sample = 16;
    config.channels = 2;

    if (!i2s.begin(config)) {
        Serial.println("ERROR: I2S couldn't initialize");
        while (1);
    }
    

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


    //AudioToolsLogger.begin(Serial, AudioToolsLogLevel::Info);  
    metadata.setCallback(printMetaData);
    metadata.begin();
    decoder.begin();

    multi.add(metadata);
    multi.add(decoder);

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
            copier.begin(multi, mp3File);
            return;
    }

    // button song skipping logic
    unsigned long currentmillis = millis();
    if (digitalRead(forwardButton) == HIGH && currentmillis - lastActionTime >= COOLDOWN_MS) {
        Serial.println("BUTTON PRESSED");
        lastActionTime = currentmillis + COOLDOWN_MS;
        foundSong = false;
        copier.end();
        mp3File.close();
        return;
    }   

    if (!copier.copy()) {
        Serial.println("Playback finished.");
        foundSong = false;
        copier.end();
        mp3File.close();
        return;
    }

}
