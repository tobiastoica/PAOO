#include "ChargingStation.h"
#include "SemaphoreGuard.h"
#include <chrono>
#include <iostream>
#include <thread>

namespace Concurrency {

    void ChargingStation::chargeCar(std::unique_ptr<ChargeJob> job) {
        if (!job) {
            return;
        }

        {
            std::lock_guard<std::mutex> lock(m_logMutex);
            std::cout << "    [Cerere #" << job->getId() << "] " << job->getCarName()
                      << " asteapta un loc liber...\n";
        }

        // Semafor RAII: blocheaza daca ambele locuri sunt ocupate, elibereaza la iesirea din functie
        SemaphoreGuard<2> slotGuard(m_slots);

        {
            std::lock_guard<std::mutex> lock(m_logMutex);
            std::cout << "    [Cerere #" << job->getId() << "] " << job->getCarName()
                      << " a ocupat un slot si se incarca (" << job->getDurationMs() << " ms)\n";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(job->getDurationMs()));

        {
            std::lock_guard<std::mutex> lock(m_logMutex);
            ++m_completedCount;
            std::cout << "    [Cerere #" << job->getId() << "] " << job->getCarName()
                      << " a terminat incarcarea! (Elibereaza slotul)\n";
        }
    } // slotGuard elibereaza semaforul, iar unique_ptr<ChargeJob> este distrus automat

    int ChargingStation::getCompletedCount() const {
        std::lock_guard<std::mutex> lock(m_logMutex);
        return m_completedCount;
    }

} // namespace Concurrency
