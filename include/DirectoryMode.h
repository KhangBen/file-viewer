#pragma once
#include "FileMode.h"
#include <filesystem>

class DirectoryMode : public FileMode
{
    private:
        filesystem::path selectedDirectory;
    public:
        DirectoryMode(string filePath);
        string getTargetFile() override;

};