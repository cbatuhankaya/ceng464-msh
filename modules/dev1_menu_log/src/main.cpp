#include "dev1/FileLogger.h"
#include "dev1/MenuController.h"
#include "dev1/MSHFacade.h"
#include <iostream>

int main() {
    if (!FileLogger::getInstance().open("msh.log")) {
        std::cerr << "Warning: could not open msh.log; logging is disabled.\n";
    }

    MSHFacade facade;
    MenuController menu(facade);
    menu.run(std::cin, std::cout);

    // Safe if ShutdownCommand already closed the logger.
    FileLogger::getInstance().close();
    return 0;
}
