#include "MenuData.h"

MenuData::MenuData() {}

bool MenuData::actionExistsAux(const std::string& name) const {
    return actions.find(name) != actions.end();
}

const std::string MenuData::actionPrefix(const std::string& name) const {
    for (const auto& [commandName, actionData] : actions) {
        if (actionData.getPrefixLength() > 0 && name.substr(0, actionData.getPrefixLength()) == commandName) {
            return commandName;
        }
    }
    return "";
}

void MenuData::addAction(const ActionFunctionData& function) {
    if (!actionExistsAux(function.getName())) {
        actions[function.getName()] = function;
    }
}

bool MenuData::actionExists(const std::string& name) const {
    return actionExistsAux(name) || !actionPrefix(name).empty();
}

const ActionFunctionData& MenuData::getAction(const std::string& name) {
    static ActionFunctionData defaultAction; // Static default action
    if (actionExistsAux(name)) {
        return actions.at(name);
    }
    std::string prefixMatch = actionPrefix(name);
    if (!prefixMatch.empty()) {
        return actions.at(prefixMatch);
    }
    return defaultAction;
}

void MenuData::printActionHelp(std::ostream& out) const {
    out << "Options are:\n";
    for (const auto& [commandName, actionData] : actions) {
        out << "  " << commandName << " - " << actionData.getDescription() << "\n";
    }
    out << "\n";
}
