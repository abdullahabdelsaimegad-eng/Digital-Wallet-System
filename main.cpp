#include <iostream>
#include <exception>

#include "UI/ConsoleApp.h"

int main() {

    try {

        ConsoleApp app;

        app.run();

    }
    catch (const std::exception& ex) {

        std::cerr
            << "\nApplication Error: "
            << ex.what()
            << '\n';

        return 1;
    }
    catch (...) {

        std::cerr
            << "\nAn unexpected error occurred.\n";

        return 1;
    }

    return 0;
}