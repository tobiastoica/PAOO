#include <iostream>
#include <utility>
#include <vector>
#include "Car.h"
#include "ElectricScooter.h"

int main() {
    std::cout << "======================================================================\n";
    std::cout << "  PAOO - Lucrarea 7: Operatori, Mostenire, Interfete si Namespaces    \n";
    std::cout << "======================================================================\n";

    // 1. Namespaces: folosire explicita (Transport::Car) si declaratie using
    using Transport::ElectricScooter;

    std::cout << "\n--- 1. Supraincarcarea operatorilor (Copy/Move Assignment, +=, ==, <<) ---\n";
    Transport::Car c1("Dacia Logan", 2022, 40.0, 4, 6.5);
    Transport::Car c2("Temporar", 2000, 10.0, 2, 8.0);
    Transport::Car c3("Destinatie", 2010, 5.0, 4, 7.0);

    std::cout << "Stare initiala:\n";
    std::cout << "    c1: " << c1 << "\n";
    std::cout << "    c2: " << c2 << "\n";

    std::cout << "\nCopy assignment (c2 = c1) si verificare egalitate:\n";
    c2 = c1;
    std::cout << "    c1 == c2 ? " << (c1 == c2 ? "Da" : "Nu") << "\n";

    std::cout << "\nAuto-atribuire (c2 = c2):\n";
    c2 = c2;

    std::cout << "\nOperator += (alimentare c2 cu 15 L):\n";
    c2 += 15.0;
    std::cout << "    c2 dupa += 15: " << c2 << "\n";

    std::cout << "\nMove assignment (c3 = std::move(c1)):\n";
    c3 = std::move(c1);
    std::cout << "    c3: " << c3 << "\n";
    std::cout << "    c1 (dupa mutare): " << c1 << "\n";

    std::cout << "\n--- 2. Mostenire, Functii Virtuale, Pur Virtuale si Interfata ---\n";
    ElectricScooter s1("Xiaomi Pro 2", 2023, 80.0, 25);

    std::vector<Transport::Vehicle*> fleet;
    fleet.push_back(&c2);
    fleet.push_back(&c3);
    fleet.push_back(&s1);

    for (const Transport::Vehicle* v : fleet) {
        v->start();
        v->describe();
        Transport::Utils::printSummary(*v); // Apel prin interfata IDrivable&
    }

    std::cout << "\n======================================================================\n";
    std::cout << "  Toate testele pentru Lucrarea 7 au rulat cu succes!                 \n";
    std::cout << "======================================================================\n";

    return 0;
}
