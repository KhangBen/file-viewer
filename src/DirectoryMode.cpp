#include "DirectoryMode.h"
#include <filesystem>
#include <string>

// namespace fs = std:filesystem

DirectoryMode::DirectoryMode(string directoryPath)
{
    this->selectedDirectory = directoryPath;
}

string DirectoryMode::getTargetFile()
{
    filesystem::file_time_type latestTime = filesystem::file_time_type::min();
    filesystem::path recentFile; 

    // Check if the path exists and is a directory
    if (filesystem::exists(this->selectedDirectory) && filesystem::is_directory(this->selectedDirectory))
    {
        // looping through the folder 
        for (const auto& entry : filesystem::directory_iterator(this->selectedDirectory))
        {
            // checks regular file and correct file type
            if (entry.is_regular_file() && (entry.path().extension() == ".log" || entry.path().extension() == ".txt"))
            {
                // cout << entry.path().filename() << " regular file " << entry.path().extension() << endl;
                auto currentWriteTime = entry.last_write_time();

                if (currentWriteTime > latestTime) 
                {
                    latestTime = currentWriteTime;
                    recentFile = entry.path();
                }
                
            }
        }

        return recentFile.string();
    }
    else
        return "";

}