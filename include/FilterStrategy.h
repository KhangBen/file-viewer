#pragma once
#include "RegexStrategy.h"

class FilterStrategy : public RegexStrategy
{
    public:
        ProcessResult process(const regex& pattern, const string& data) override;
};