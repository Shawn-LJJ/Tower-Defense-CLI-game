#pragma once
#include <iostream>
#include <limits>

// all input handling related task are under this namespace
namespace InputHandler {

    // check if there is eof, if so then just quit
    inline void checkEOF() {
        if (std::cin.eof()) {
            std::cout << "EOF detected. Exiting...\n";
            std::exit(0);
        }
    }

    // checks the input stream whether it encounters some erronous input that can create undefined behaviour, returns true if there is error
    inline bool checkCin(bool checkBuffer = false) {   // parameter checkBuffer will also check if there is extra content in the buffer      
        
        checkEOF();

        // if the input stream is in error state, or if allowed to check buffer, check if there is extra content, if so, consider it as invalid input
        if (!std::cin || (checkBuffer && std::cin.peek() != '\n')) {
            std::cout << "Invalid input!\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');     // clears the entire input buffer until \n
            return true;
        }

        return false;
    }
}