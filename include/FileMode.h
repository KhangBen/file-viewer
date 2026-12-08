#ifndef FILEMODE_H
#define FILEMODE_H

#include "Subject.h"
#include <iostream>
#include <cstdint>
using namespace std;

class FileMode : public Subject
{
    private:
    string readFile();

    protected:
        string filePath;
        uintmax_t fileSize;
        uintmax_t lastReadPosition;

    public:
        FileMode();
        void checkForUpdates();
        virtual string getTargetFile() = 0;
        virtual ~FileMode();
};

#endif
