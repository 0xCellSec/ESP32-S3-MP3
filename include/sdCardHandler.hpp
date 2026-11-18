#pragma once

#ifndef SDCARDHANDLER_HPP
#define SDCARDHANDLER_HPP

#include <SPI.h>
#include <SD.h>
#define csPin 10

namespace ManageSDCard {
    void initSDCard();

    void readDirectory(File dir, int numTabs);
    void readFile(char* file);

};
#endif