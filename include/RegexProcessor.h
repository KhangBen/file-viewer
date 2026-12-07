#pragma once
#include <vector>
#include <regex>
#include "RegexStrategy.h"
#include "HighlightStrategy.h"
#include "FilterStrategy.h"

enum class RuleType
{
    HIGHLIGHT,
    FILTER
};

struct RegexRule
{
    string patternText;
    regex pattern;
    RegexStrategy* regexStrategy; 
    RuleType type;
};

class RegexProcessor
{
    private:
        vector<RegexRule> regexRules;
        HighlightStrategy highlightStrategy;
        FilterStrategy filterStrategy;

    public:
        RegexProcessor() = default; // default constructor
        RegexProcessor(const RegexProcessor&) = delete; // prevents creating a copy of an existing processor
        RegexProcessor& operator=(const RegexProcessor&) = delete; // prevent assigning one processor to another
        bool addRule(const string& pattern, RuleType type);
        void removeRule(const int index);
        void clearRule();
        ProcessResult process(const string& data);
        const vector<RegexRule>& getRules() const;

};