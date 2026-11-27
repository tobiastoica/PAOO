#ifndef CHARGE_JOB_H
#define CHARGE_JOB_H

#include <iostream>
#include <string>

namespace Concurrency {

    /**
     * @brief Cerere de incarcare gestionata prin std::unique_ptr.
     */
    class ChargeJob {
    private:
        int m_id;
        std::string m_carName;
        int m_durationMs;

    public:
        ChargeJob(int id, const std::string& carName, int durationMs)
            : m_id(id), m_carName(carName), m_durationMs(durationMs) {}

        ~ChargeJob() {
            // Destructor apelat automat cand unique_ptr iese din scope
        }

        int getId() const { return m_id; }
        const std::string& getCarName() const { return m_carName; }
        int getDurationMs() const { return m_durationMs; }
    };

} // namespace Concurrency

#endif // CHARGE_JOB_H
