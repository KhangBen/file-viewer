#ifndef FILEMODE_H
#define FILEMODE_H

#include <iostream>
using namespace std;

class FileMode
{
    private:
    string readFile();

    protected:
        string filePath;
        uintmax_t fileSize;
        uintmax_t lastReadPosition;

    public:
        FileMode(string filePa);
        bool checkForUpdates();
        virtual string getTargetFile() = 0;
        virtual ~FileMode();
};

#endif