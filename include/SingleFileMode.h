#pragma once
#include "FileMode.h"
#include <string>

class SingleFileMode : public FileMode
{
    private:
        string selectedFilePath; 

    public:
        SingleFileMode(string filePa);
        string getTargetFile() override; 
};
