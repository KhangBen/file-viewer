#include "SingleFileMode.h"

SingleFileMode::SingleFileMode(string filePath)
{
    this->selectedFilePath = filePath;
}

string SingleFileMode::getTargetFile()  
{
    return this->selectedFilePath;
}