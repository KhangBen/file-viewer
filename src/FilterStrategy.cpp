#include "FilterStrategy.h"

ProcessResult FilterStrategy::process(const regex& pattern, const string& data)
{
    ProcessResult result;
    // store the data
    result.data = data;

    // return true or false
    result.hidden = regex_search(data, pattern);

    return result;
}