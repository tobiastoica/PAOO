#include <iostream>
#include "Item13_ResourceManagement.h"
#include "Item14_CopyingBehavior.h"

int main() {
    std::cout << "======================================================================\n";
    std::cout << "  PAOO - Lucrarea 6: Effective C++ (Scott Meyers)                     \n";
    std::cout << "  Item 13 si Item 14                                                  \n";
    std::cout << "======================================================================\n";

    // Item 13: Use objects to manage resources
    Item13::runDemo();

    // Item 14: Think carefully about copying behavior in resource-managing classes
    Item14::runDemo();

    std::cout << "\n======================================================================\n";
    std::cout << "  Toate testele pentru Lucrarea 6 au rulat cu succes!                 \n";
    std::cout << "======================================================================\n";

    return 0;
}
