#include "RegexProcessor.h"

bool RegexProcessor::addRule(const string& pattern, RuleType type)
{
    RegexRule rule;
    rule.patternText = pattern;
    rule.type = type; 

    try
    {
        rule.pattern = pattern;
    } catch (const regex_error& e) {
        return false;
    }
    
    switch(type)
    {
        case RuleType::HIGHLIGHT:
            rule.regexStrategy = &highlightStrategy; 
            break;
        case RuleType::FILTER:
            rule.regexStrategy = &filterStrategy;
            break;
        default:
            return false;
    }

    regexRules.push_back(rule);
    return true;
}

void RegexProcessor::removeRule(const int index)
{
    // check if the index is within bounds
    if (index >= 0 && index < regexRules.size())
        regexRules.erase(regexRules.begin() + index);
}

void RegexProcessor::clearRule()
{
    regexRules.clear();
}

ProcessResult RegexProcessor::process(const string& data)
{
    ProcessResult result;
    result.data = data;

    for (const RegexRule& x : regexRules)
    {
        ProcessResult temp;
        temp = x.regexStrategy->process(x.pattern, data);
        result.highlighted = result.highlighted || temp.highlighted;
        result.hidden = result.hidden || temp.hidden;
    }

    return result;
}

const vector<RegexRule>& RegexProcessor::getRules() const
{
    return regexRules;
}


