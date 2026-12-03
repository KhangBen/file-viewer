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
    // getting the target file location path
    string targetFileLocation = getTargetFile();

    // if the filepath str is empty, return empty str
    if (targetFileLocation.empty())
        return "";

    // if the location changed, then change the filePath and the last read position
    if (targetFileLocation != this->filePath) {
        this->filePath = targetFileLocation; 
        this->lastReadPosition = 0;
    }

    error_code ec;

    // getting the file size
    this->fileSize = filesystem::file_size(targetFileLocation, ec);

    // checking if the file exists in that path
    if (ec) {
        // cout << "Error (" << ec.value() << "): " << ec.message() << endl;
        this->fileSize = 0;
        this->lastReadPosition = 0;
        return "";
    }

    // there is no change to the file
    if (this->fileSize == this->lastReadPosition)
        return "";
    // there are changes to the file
    else if (this->fileSize > this->lastReadPosition)
        return readFile();
    // file got truncated or some logs to deleted
    else {
        this->lastReadPosition = 0;
        return readFile();
    }
}