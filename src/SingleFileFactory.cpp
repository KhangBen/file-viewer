#include "SingleFileFactory.h"
#include "SingleFileMode.h"
#include <string>

FileMode* SingleFileFactory::createMode(string path)
{
    return new SingleFileMode(path);
}