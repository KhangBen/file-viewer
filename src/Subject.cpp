#include "Subject.h"
#include <algorithm>

void Subject::attach(Observer* obs)
{
    observers.push_back(obs);
}

void Subject::detach(Observer* obs)
{
    observers.erase(remove(observers.begin(),
                            observers.end(), 
                            obs), observers.end());
}

void Subject::notify(FileEvent event, const string& data)
{
    for (Observer* obs : observers)
        obs->update(event, data);
}

