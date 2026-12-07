#pragma once
#include <string>
#include <regex>
using namespace std;

struct ProcessResult
{
    string data; 
    bool hidden = false;
    bool highlighted = false;
};

class RegexStrategy
{
    public:
        virtual ProcessResult process(const regex& pattern, const string& data) = 0;
        virtual ~RegexStrategy() = default;

};