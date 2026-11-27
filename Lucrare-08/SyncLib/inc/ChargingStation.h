#ifndef CHARGING_STATION_H
#define CHARGING_STATION_H

#include "ChargeJob.h"
#include <memory>
#include <mutex>
#include <semaphore>

namespace Concurrency {

    /**
     * @brief Statie de incarcare cu maxim 2 locuri simultane (semafor)
     * si logare protejata prin mutex RAII (std::lock_guard).
     */
    class ChargingStation {
    private:
        std::counting_semaphore<2> m_slots{2};
        mutable std::mutex m_logMutex;
        int m_completedCount = 0;

    public:
        ChargingStation() = default;
        ~ChargingStation() = default;

        void chargeCar(std::unique_ptr<ChargeJob> job);
        int getCompletedCount() const;
    };

} // namespace Concurrency

#endif // CHARGING_STATION_H
