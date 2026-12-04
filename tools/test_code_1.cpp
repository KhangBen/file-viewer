#include <iostream>
#include <filesystem>
#include <typeinfo>

using namespace std;

int main() 
{
    filesystem::path currentDirectory = "/Users/khangh/Documents/CSUSM/4th-year-fall/cs542-se/Final_Project/FileViewer/logs/";

    filesystem::file_time_type latestTime;
    filesystem::path recentFile;

    // Check if the path exists and is a directory
    if (filesystem::exists(currentDirectory) && filesystem::is_directory(currentDirectory))
    {
        // looping through the folder 
        for (const auto& entry : filesystem::directory_iterator(currentDirectory))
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

        cout << recentFile.filename() << " " << typeid(recentFile.filename()).name();
    }
    else
        cout << "Invalid Directory" << endl;


}
