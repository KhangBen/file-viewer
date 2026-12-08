#include "FileViewerFacade.h"
#include "SingleFileFactory.h"
#include "DirectoryFactory.h"

FileViewerFacade::FileViewerFacade(Observer* obs) : observer(obs) {}

FileViewerFacade::~FileViewerFacade()
{
    delete activeMode;
    activeMode = nullptr;
}

void FileViewerFacade::openFile(const string& path)
{
    // creating SingleFileFactory object
    SingleFileFactory singleFactory;

    //  delete previous monitoring object
    delete activeMode;
    activeMode = nullptr;

    // create new fileMode and return the object
    activeMode = singleFactory.createMode(path);

    if (activeMode == nullptr) 
    {
        return;
    }

    // attach the stored observer
    activeMode->attach(observer);

    checkForUpdates();

}

void FileViewerFacade::openDirectory(const string& path)
{
    // create directory factory object
    DirectoryFactory directoryFactory;

    // delete previous monitoring object
    delete activeMode;
    activeMode = nullptr;

    // call createMode() with the selected path and store returned object in activeMode
    activeMode = directoryFactory.createMode(path);

    if (activeMode == nullptr) 
    {
        return;
    }

    // Register MainWindow with the new Subject
    activeMode->attach(observer);

    checkForUpdates();

}

void FileViewerFacade::checkForUpdates()
{
    if (activeMode == nullptr) 
    {
        return;
    }

    activeMode->checkForUpdates();
}

