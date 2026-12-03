#include "SingleFileMode.h"

SingleFileMode::SingleFileMode(string filePa)
{
    this->selectedFilePath = filePa;
}

string SingleFileMode::getTargetFile()  
{
    return this->selectedFilePath;
}