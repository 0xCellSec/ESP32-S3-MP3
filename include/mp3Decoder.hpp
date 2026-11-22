#pragma once 
#ifndef MP3DECODER_HPP
#define MP3DECODER_HPP

#include "MP3DecoderHelix.h"


namespace Protocol {
    struct __attribute__((packed)) ID3Frame;
    struct __attribute__((packed)) TIT2Frame;
    struct __attribute__((packed)) TPE2Frame;

    void parseID3(uint8_t* buffer);
    void hexDumpFile(uint8_t* buffer, size_t length);
    void playback();
}


#endif