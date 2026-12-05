#pragma once
#include "FileMode.h"
#include <string>

class FileModeFactory
{
    public:
        virtual FileMode* createMode(string path) = 0;
        virtual ~FileModeFactory() = default;
};