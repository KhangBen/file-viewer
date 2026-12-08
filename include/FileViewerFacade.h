#pragma once

#include "FileMode.h"
#include "Observer.h"


class FileViewerFacade
{
    private:
        FileMode* activeMode = nullptr;
        Observer* observer;

    public:
        FileViewerFacade(const FileViewerFacade&) = delete;
        FileViewerFacade& operator=(const FileViewerFacade&) = delete;
        FileViewerFacade(Observer* obs);
        ~FileViewerFacade();
        void openFile(const string& path);
        void openDirectory(const string& path);
        void checkForUpdates();

};