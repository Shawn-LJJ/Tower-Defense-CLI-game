#include <iostream>
#include <string_view>
#include "input.h"

void menu() 
{
    const std::string_view menuMessage {
        "\nMain menu\n"
        "----------------\n"
        "1. Start game\n"
        "2. Game settings\n"
        "3. Exit\n"
        ">> "
        };

    while (true) {
        std::cout << menuMessage;

        // get the user input, and if user enters gibberish, skip the remaining of the loop and prompt again
        int userOption {};
        std::cin >> userOption;
        std::cout << '\n';
        if (InputHandler::checkCin(true)) continue;

        switch (userOption) {
            case 1:
                std::cout << "starting game...\n";
                break;
            
            case 2:
                std::cout << "game setting...\n";
                break;

            case 3:
                return;
            
            default:
                std::cout << "Invalid option!\n";
        }
    }

}