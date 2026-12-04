#pragma once
#include "FileModeFactory.h"

class DirectoryFactory : public FileModeFactory
{
    public:
        FileMode* createMode(string path) override;
};