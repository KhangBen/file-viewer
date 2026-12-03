#include "FileMode.h"
#include <filesystem>
#include <fstream>

FileMode::FileMode()
{
    this->filePath = "";
    this->fileSize = 0;
    this->lastReadPosition = 0;
}

FileMode::~FileMode()
{
    
}

string FileMode::readFile()
{
    string newContent = "";
    string line = "";

    // reading file
    ifstream file(this->filePath);

    // checking if the file opened successfully
    if (!file.is_open()) {
        return "";
    }

    // move the read pointer to the lastReadPosition from the start of the file
    file.seekg(this->lastReadPosition, std::ios::beg);

    while (getline(file, line)) {
        newContent += line + "\n";
        // updating last read position
        // add 1 because getline excludes \n
        this->lastReadPosition += line.size() + 1;
    }
        
    file.close();
    return newContent; 
}

string FileMode::checkForUpdates()
{
    string targetFileLocation = getTargetFile();

    if (targetFileLocation.empty())
        return "";

    if (targetFileLocation != this->filePath) {
        this->filePath = targetFileLocation; 
        this->lastReadPosition = 0;
    }

    this->fileSize = filesystem::file_size(targetFileLocation);

    if (this->fileSize == this->lastReadPosition)
        return "";
    else if (this->fileSize > this->lastReadPosition)
        return readFile();
    // return to this to finish, because a file size could be smaller after removing some logs
    else
        return "File got corrupted or removed.";
}