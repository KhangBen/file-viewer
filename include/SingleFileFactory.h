#pragma once
#include "FileModeFactory.h"
#include <string>

class SingleFileFactory : public FileModeFactory
{
    public:
        FileMode* createMode(string path) override;

};