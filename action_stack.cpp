#include "action_stack.h"

void ActionStack::push(const std::string& action) {
    actions.push_back(action);
}

std::string ActionStack::pop() {
    if (actions.empty()) return "Nothing to undo";
    std::string action = actions.back();
    actions.pop_back();
    return action;
}

bool ActionStack::empty() const {
    return actions.empty();
}
