#include "HighlightStrategy.h"

ProcessResult HighlightStrategy::process(const regex& pattern, const string& data)
{
    ProcessResult result; 
    // store the data
    result.data = data; 

    // return true or false
    result.highlighted = regex_search(data, pattern);

    return result; 
}