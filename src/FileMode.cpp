#include "FileMode.h"
#include <filesystem>


FileMode::FileMode(string filePa)
{
    this->filePath = filePa;
    this->fileSize = 0;
    this->lastReadPosition = 0;
}

FileMode::~FileMode()
{
    
}

string FileMode::readFile()
{
    if(!checkForUpdates())
        return;
    
    // updating last read position
    this->lastReadPosition = fileSize;

    

    


}

bool FileMode::checkForUpdates()
{
    this->fileSize = filesystem::file_size(filePath);
    if (this->fileSize == this->lastReadPosition)
        return false;
    else
        return true;
}