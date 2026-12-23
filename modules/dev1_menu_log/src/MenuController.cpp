#include "dev1/MenuController.h"
#include "dev1/FileLogger.h"
#include <iostream>
#include <sstream>
#include <string>

MenuController::MenuController(MSHFacade& facade) : m_facade(facade) {
    registerCommands();
}

MenuController::~MenuController() {
    std::map<int, Command*>::iterator it;
    for (it = m_commands.begin(); it != m_commands.end(); ++it) {
        delete it->second;
    }
    m_commands.clear();
}

void MenuController::registerCommands() {
    m_commands[1] = new GetHomeStatusCommand();
    m_commands[2] = new AddDeviceCommand();
    m_commands[3] = new RemoveDeviceCommand();
    m_commands[4] = new PowerOnCommand();
    m_commands[5] = new PowerOffCommand();
    m_commands[6] = new ChangeModeCommand();
    m_commands[7] = new ChangeStateCommand();
    m_commands[8] = new ManualCommand();
    m_commands[9] = new AboutCommand();
    m_commands[10] = new ShutdownCommand();
}

void MenuController::displayMenu(std::ostream& out) const {
    out << "\n========== MY SWEET HOME (MSH) ==========\n"
        << "[1] Get Home Status (Show state and mode, information about sensors and actuators)\n"
        << "[2] Add Device - (L)ight, Smoke & Gas (D)etectors, (C)amera, (T)V\n"
        << "[3] Remove Device - (L)ight, Smoke & Gas (D)etectors, (C)amera, (T)V\n"
        << "[4] Power on Device - (L)ight, Smoke & Gas (D)etectors, (C)amera, (T)V, (S)ound System\n"
        << "[5] Power off Device - (L)ight, Smoke & Gas (D)etectors, (C)amera, (T)V, (S)ound System\n"
        << "[6] Change Mode - (N)ormal, (E)vening, (P)arty, (C)inema\n"
        << "[7] Change State - (N)ormal, (H)igh Performance, (L)ow Power, (S)leep, (P)revious one\n"
        << "[8] Manual (Display manual)\n"
        << "[9] About (information about product and developers)\n"
        << "[10] Shutdown (shut down the system)\n"
        << "Select (1-10) and press Enter: ";
}

// Returns false only when the input stream ends. choice stays 0 for invalid input.
bool MenuController::readChoice(std::istream& in, std::ostream& out, int& choice) const {
    choice = 0;
    std::string line;
    do {
        // Blank lines (e.g. a newline left behind by a sub-prompt) are skipped.
        if (!std::getline(in, line)) return false;
    } while (line.find_first_not_of(" \t\r") == std::string::npos);

    std::istringstream parser(line);
    int value = 0;
    char extra = '\0';
    if (!(parser >> value) || (parser >> extra)) {
        out << "Invalid input. Please enter a number from 1 to 10.\n";
        m_facade.logAction("Invalid menu input: " + line);
    } else if (value < 1 || value > 10) {
        out << "Invalid choice. Please enter a number from 1 to 10.\n";
        m_facade.logAction("Out-of-range menu choice: " + line);
    } else {
        choice = value;
    }
    return true;
}

void MenuController::run(std::istream& in, std::ostream& out) {
    bool running = true;
    while (running) {
        int choice = 0;
        displayMenu(out);
        if (!readChoice(in, out, choice)) {
            // End of input: shut down cleanly through ShutdownCommand.
            out << "\nInput stream closed.\n";
            m_facade.logAction("Input stream closed");
            choice = 10;
        }

        std::map<int, Command*>::iterator it = m_commands.find(choice);
        if (it == m_commands.end()) continue;

        Command* command = it->second;
        command->execute(m_facade, in, out);
        m_facade.logAction("Command completed: " + command->getName());

        if (command->isExit()) {
            running = false;
            out << "MSH is shutting down. Goodbye.\n";
            FileLogger::getInstance().close();
        }
    }
}
