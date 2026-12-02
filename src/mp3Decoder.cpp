#include "mp3Decoder.hpp"

#define DIN 7
#define BCK 5
#define LCK 6


namespace Protocol {
    I2SStream* i2s = nullptr;
    MultiOutput* multi = nullptr;
    StreamCopy* copier = nullptr;
    EncodedAudioStream* decoder = nullptr;

    struct __attribute__((packed)) ID3Frame {
        char id[3];
        uint8_t version;
        uint8_t revision;
        uint8_t flags;
        uint8_t size[4];
    };

    struct __attribute__((packed)) TIT2Frame {
        char tit2[4];
        uint8_t size[4];
        uint8_t flags[2];
    };

    struct __attribute__((packed)) TPE2Frame {
        char tpe2[4];
        uint8_t size[4];
        uint8_t flags[2];
    };


    ID3Frame id;
    TIT2Frame tit2;
    TPE2Frame tpe2;

    void initDecoder() {
        i2s = new I2SStream();
        multi = new MultiOutput();
        copier = new StreamCopy();
        decoder = new EncodedAudioStream(i2s, new MP3DecoderHelix());
        // setup i2s
        auto config = i2s->defaultConfig(TX_MODE);

        config.pin_bck = BCK;
        config.pin_ws = LCK;
        config.pin_data = DIN;

        config.sample_rate = 44100;
        config.bits_per_sample = 16;
        config.channels = 2;

        if (!i2s->begin(config)) {
            Serial.println("ERROR: I2S couldn't initialize");
            while (1);
        }


        //AudioToolsLogger.begin(Serial, AudioToolsLogLevel::Info);  
        decoder->begin();
        multi->add(*decoder);
    
    }

    String parseID3(uint8_t* buffer) {
        String songName;
        // identifies and saves TIT2 metadata
        memcpy(&id, buffer, sizeof(ID3Frame));
        memcpy(&tit2, &buffer[10], sizeof(TIT2Frame));
        uint32_t size;

        // ID3 identity check
        if (id.id[0] != 'I' && id.id[1] != 'D' && id.id[2] != '3') {
            songName = "N/A";
        }

        if ( tit2.tit2[0] == 'T' && tit2.tit2[1] == 'I' && tit2.tit2[2]== 'T' && tit2.tit2[3] == '2') {
            Serial.println("\n TIT2 found");
            size = 
                ((uint32_t)tit2.size[0] << 24) |
                ((uint32_t)tit2.size[1]) << 16 | 
                ((uint32_t)tit2.size[2] << 8) | 
                tit2.size[3];

            Serial.print("Frame size: ");
            Serial.println(size);

            char string[size + 1];
            size_t j = 0;
            for(size_t i = 0; i  < size; i += 2) {
                uint16_t character = buffer [23 + i] | ((uint16_t)buffer[24 + i] << 8);
                string[j++] = (char)character;
            }
            string[size] = '\0';
            Serial.print("Song name: ");
            Serial.println(string);

            songName = String(string);
        }
        return songName;
    }

    void hexDumpFile(uint8_t* buffer, size_t lenght) {
        uint8_t lowernibble;
        uint8_t uppernibble;

        char lookup[16] = {
            '0','1','2','3','4','5','6','7','8','9',
            'A','B','C','D','E','F'
        };
        for (size_t i = 0; i < lenght; i++){
            if (i % 16 == 0) Serial.println();
            lowernibble = buffer[i] & 0x0F;
            uppernibble = (buffer[i] & 0xF0) >> 4;

            Serial.print(lookup[uppernibble]);
            Serial.print(lookup[lowernibble]);
            Serial.print(" "); 
        }
        Serial.println();
    }
}