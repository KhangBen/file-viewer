#include "DirectoryFactory.h"
#include "DirectoryMode.h"

FileMode* DirectoryFactory::createMode(string path)
{
    return new DirectoryMode(path);
}