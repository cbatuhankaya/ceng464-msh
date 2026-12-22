#ifndef DEV1_MENU_CONTROLLER_H
#define DEV1_MENU_CONTROLLER_H

#include "dev1/Command.h"
#include <map>

class MenuController {
public:
    explicit MenuController(MSHFacade& facade);
    ~MenuController();
    void run(std::istream& in, std::ostream& out);

private:
    MenuController(const MenuController&);
    MenuController& operator=(const MenuController&);

    void registerCommands();
    void displayMenu(std::ostream& out) const;
    bool readChoice(std::istream& in, std::ostream& out, int& choice) const;

    MSHFacade& m_facade;
    std::map<int, Command*> m_commands;
};

#endif // DEV1_MENU_CONTROLLER_H
