#pragma once
#include <string>
using namespace std;

enum class FileEvent 
{
    FILE_CHANGED,
    NEW_CONTENT
};

class Observer
{
    public:
        virtual void update(FileEvent event, const string& data) = 0;
        virtual ~Observer() = default;
};