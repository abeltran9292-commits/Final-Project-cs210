#ifndef ACTION_STACK_H
#define ACTION_STACK_H

#include <string>
#include <vector>

class ActionStack {
    std::vector<std::string> actions;

public:
    void push(const std::string& action);
    std::string pop();
    // TODO: connect records to reversible checkout commands.
};

#endif
