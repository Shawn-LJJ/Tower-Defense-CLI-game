#include <iostream>
#include <string_view>
#include "menu.h"

/*
TODO: 
- implement the ability to upgrade units
- add a new setting for random damage based on poisson distribution
*/

int main()
{
    // display a welcome message every time the user runs the program
    const std::string_view welcomeMessage {"Welcome to the tower defense game!\n"};     // lol i cant think of a better welcome message
    std::cout << welcomeMessage;

    // then load up the menu
    menu();

    // then finally a goodbye message because why not
    const std::string_view goodbyeMessage {"Goodbye!\n"};
    std::cout << goodbyeMessage;
    return EXIT_SUCCESS;
}