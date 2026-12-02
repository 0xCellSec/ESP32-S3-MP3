#include <SD.h>
#include <ESP_I2S.h>
#include <vector>

#include "sdCardHandler.hpp"
#include "mp3Decoder.hpp"

#include <Wire.h>
#include <U8g2lib.h>

#define playlistDirectory "/Playlists/Top/"
#define forwardButton 3
#define backButton 8
#define playButton 18

File root;
File mp3Directory;
File mp3File;


bool foundSong = false;
unsigned long lastActionTime = 0;
const unsigned long COOLDOWN_MS = 800;
bool isPaused = false;

std::vector<String> playlist;
int currentSongIndex = 0;


U8G2_SH1107_128X128_F_HW_I2C u8g2(
    U8G2_R0,
    U8X8_PIN_NONE
);

void setup() 
{
    Serial.begin(115200);

    delay(5000);
    Serial.println("");
    Serial.println(F("+++ Setup."));

    ManageSDCard::initSDCard();
    Protocol::initDecoder();

    pinMode(forwardButton, INPUT_PULLDOWN);
    pinMode(backButton, INPUT_PULLDOWN);
    pinMode(playButton, INPUT_PULLDOWN);
    
    // SH1107 screen test
    Wire.begin(1, 2);

    u8g2.begin();

    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_6x10_tr);
    u8g2.drawStr(10, 30, "MP3 Player");
    u8g2.drawStr(10, 50, "Display ready!");
    u8g2.sendBuffer();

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

    while(true) {
        mp3Directory = SD.open(playlistDirectory , FILE_READ);
        if (mp3Directory && mp3Directory.isDirectory()) {
            Serial.println("Directory successfully opened!");
            break;
        }

        Serial.println("Failed to open directory. Retrying...");
        mp3Directory.close();

        delay(1000);
    }
    while (File entry = mp3Directory.openNextFile()) {
        Serial.println(entry.name());
        playlist.push_back(entry.name());
        entry.close();
    }

}

void loop() {   

    // cirucmstantial setup
    if (!foundSong){
        delay(700);
        Protocol::copier->end();
        mp3File.close();
        mp3File = SD.open((String(playlistDirectory) + playlist[currentSongIndex]), FILE_READ);

        if (!mp3File) {
            Serial.println("ERROR: could not open File or directory");
            return;
        } 

        if (mp3File.isDirectory()) {
            Serial.print("ERROR: file is a directory");
            return;
        }

            foundSong = true;

            uint8_t buffer[512] = {0};
            size_t bytesRead = mp3File.read(buffer, sizeof(buffer));

            String songName = Protocol::parseID3(buffer);
            u8g2.clearBuffer();
            u8g2.drawStr(40, 50, songName.c_str());
            u8g2.sendBuffer();

            mp3File.seek(0);

            Protocol::copier->begin(*Protocol::multi, mp3File);
            return;
    }


   unsigned long currentmillis = millis();
    if (currentmillis - lastActionTime >= COOLDOWN_MS) {
        if (digitalRead(forwardButton) == HIGH) {
            Serial.println("FORWARD");

            lastActionTime = currentmillis;
            
            currentSongIndex++;
            
            foundSong = false;
            return;
        }

        if (currentSongIndex >= 0 && currentSongIndex <= playlist.size() - 1 && digitalRead(backButton) == HIGH) {
            Serial.println("BACKWARDS");

            lastActionTime = currentmillis;
            
            currentSongIndex--;
            
            foundSong = false;
            return;
        }

        if(digitalRead(playButton) == HIGH) {
            Serial.println("PLAY/PAUSED");
            isPaused = !isPaused;
            lastActionTime = currentmillis;
        }
    }   

    if(!isPaused) {
        if (!Protocol::copier->copy()) {
            Serial.println("Playback finished.");
            
            currentSongIndex++;

            foundSong = false;
            return;
        }
    }

}
