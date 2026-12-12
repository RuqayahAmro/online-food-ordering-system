// Online Food Ordering System Using Design Patterns
// Entry point: creates the console application and runs it.
//
// Usage:
//   FoodOrderingApp           interactive mode (keyboard)
//   FoodOrderingApp --echo    also prints each input line (useful when
//                             input is redirected from a script file)

#include <exception>
#include <iostream>
#include <string>

#include "ConsoleApp.h"

int main(int argc, char* argv[]) {
    bool echoInput = false;
    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "--echo") {
            echoInput = true;
        }
    }

    try {
        ConsoleApp app(std::cin, std::cout, echoInput);
        app.run();
    } catch (const std::exception& error) {
        // Last line of defence: report unexpected errors instead of crashing.
        std::cerr << "Unexpected error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
