#pragma once
#include "RegexStrategy.h"

class HighlightStrategy : public RegexStrategy
{
    public:
        ProcessResult process(const regex& pattern, const string& data) override;

};