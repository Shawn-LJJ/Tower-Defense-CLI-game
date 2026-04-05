#include <string_view>
#include <string>
#include <iostream>
#include "setting.h"
#include "input.h"

void changeSetting(GameSetting& setting) {
    using namespace std::string_literals;

    while (true) {

        const std::string settingMessage {
        "\nSettings\n"s
        "----------------\n"s
        "1. Set number of lanes (currently: "s + std::to_string(setting.numberOfLanes) + ")\n"s
        "2. Back\n"s
        ">> "
        };

        std::cout << settingMessage;

        // get the user input, and if user enters gibberish, skip the remaining of the loop and prompt again, and why did I copy paste the code from menu.cpp
        int userOption {};
        std::cin >> userOption;
        std::cout << '\n';
        if (InputHandler::checkCin(true)) continue;

        switch (userOption) {
            case 1: {
                std::cout << "Set a new number for number of lanes\n";
                std::cout << "Minimum: " << SettingsConstraint::minNumberOfLanes << ", Maximum: " << SettingsConstraint::maxNumberOfLanes << ", Enter 0 to quit\n";

                int userOptionNumLanes {};
                std::cin >> userOptionNumLanes;
                if (InputHandler::checkCin(true) || !userOptionNumLanes) continue;  // if is an invalid input, or user enters 0, then skip the rest

                // verify the number of lanes, if its too less or too much, display error and do nothing, or else if is ok, then change
                if (SettingsConstraint::verifyNumberOfLanes(userOptionNumLanes)) {
                    setting.numberOfLanes = userOptionNumLanes;
                } else {
                    std::cout << "\nError: the inputted number of lanes is out of range!\n";
                }

                break;
            }
            
            case 2:
                return;

            default:
                std::cout << "Invalid option!\n";
        }
    }
}