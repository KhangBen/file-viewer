#pragma once
#include <vector>
#include "Observer.h"


class Subject
{
    private:
        vector <Observer*> observers; 

    protected:
        void notify(FileEvent event, const string& data);
    public:
        void attach(Observer* obs);
        void detach(Observer* obs);
        virtual ~Subject() = default;
};