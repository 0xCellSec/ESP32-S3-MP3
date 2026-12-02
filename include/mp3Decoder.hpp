#pragma once 
#ifndef MP3DECODER_HPP
#define MP3DECODER_HPP

#include <SPI.h>

#include "MP3DecoderHelix.h"
#include "AudioTools.h"
#include "AudioTools/AudioCodecs/CodecMP3Helix.h"

namespace Protocol {

    extern I2SStream* i2s;
    extern EncodedAudioStream* decoder;
    extern MultiOutput* multi;
    extern StreamCopy* copier;
    struct __attribute__((packed)) ID3Frame;
    struct __attribute__((packed)) TIT2Frame;
    struct __attribute__((packed)) TPE2Frame;

    void initDecoder();
    String parseID3(uint8_t* buffer);
    void hexDumpFile(uint8_t* buffer, size_t length);
    void playback();
}


#endif