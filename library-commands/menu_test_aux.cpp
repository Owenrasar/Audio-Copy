#include "menu_test_aux.h"
#include <iostream>

void menuUI(ApplicationData& app_data) {
    app_data.printActionHelp();
    app_data.clearToEOL();
}
void commentUI(ApplicationData& app_data) {
    app_data.clearToEOL();
}

void echoUI(ApplicationData& app_data) {
    std::string line;
    std::getline(app_data.getInputStream(), line);
    app_data.getOutputStream() << line << std::endl;
}

void quitUI(ApplicationData& app_data) {
    app_data.setDone(true);
}

int register_menu_test_commands(ApplicationData& app_data) {
    app_data.addAction({"#", commentUI, "Skip to end of line (comment)."});
    app_data.addAction({"comment", commentUI, "Skip to end of line (comment)."});
    app_data.addAction({"echo", echoUI, "Echo back the arguments given."});
    app_data.addAction({"help", menuUI, "Display help message."});
    app_data.addAction({"menu", menuUI, "Display help message."});
    app_data.addAction({"quit", quitUI, "Terminate the program."});
    return 0;
}

int menu_test(ApplicationData& app_data) {
    register_menu_test_commands(app_data);
    app_data.mainLoop();
    return 0;
}
