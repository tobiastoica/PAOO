#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <utility>
#include <vector>
#include "ChargingStation.h"

int main() {
    std::cout << "======================================================================\n";
    std::cout << "  PAOO - Lucrarea 8: Fire de executie, Semafoare, Mutex RAII & Smart Pointers\n";
    std::cout << "======================================================================\n";

    std::weak_ptr<Concurrency::ChargingStation> observer;

    {
        // std::shared_ptr partajat intre thread-ul principal si firele de executie
        auto station = std::make_shared<Concurrency::ChargingStation>();
        observer = station;

        std::cout << "\n--- 1. Verificare weak_ptr inainte de pornirea thread-urilor ---\n";
        if (auto locked = observer.lock()) {
            std::cout << "    Statia este activa (use_count = " << locked.use_count() << ")\n";
        }

        std::cout << "\n--- 2. Lansare 5 thread-uri concurente pe statie cu 2 sloturi (Semafor RAII) ---\n";
        const std::vector<std::string> cars = {
            "Dacia Spring", "Tesla Model 3", "VW ID.3", "Hyundai Kona", "Renault Zoe"
        };

        std::vector<std::thread> threads;
        for (std::size_t i = 0; i < cars.size(); ++i) {
            // Fiecare cerere este detinuta exclusiv de un std::unique_ptr
            auto job = std::make_unique<Concurrency::ChargeJob>(
                static_cast<int>(i + 1), cars[i], 90 + static_cast<int>(i * 15)
            );

            threads.emplace_back([station, j = std::move(job)]() mutable {
                station->chargeCar(std::move(j));
            });
        }

        for (std::thread& t : threads) {
            t.join();
        }

        std::cout << "\n--- 3. Rezultate dupa finalizarea thread-urilor ---\n";
        std::cout << "    Masini incarcate: " << station->getCompletedCount() << "\n";
        std::cout << "    shared_ptr use_count curent: " << station.use_count() << "\n";
    } // station iese din scope -> obiectul ChargingStation este distrus automat

    std::cout << "\n--- 4. Verificare weak_ptr dupa iesirea din scope ---\n";
    std::cout << "    observer.expired() = " << (observer.expired() ? "true (resursa eliberata)" : "false") << "\n";

    std::cout << "\n======================================================================\n";
    std::cout << "  Toate testele pentru Lucrarea 8 au rulat cu succes!                 \n";
    std::cout << "======================================================================\n";

    return 0;
}
