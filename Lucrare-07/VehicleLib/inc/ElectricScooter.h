#ifndef ELECTRIC_SCOOTER_H
#define ELECTRIC_SCOOTER_H

#include "Vehicle.h"

namespace Transport {

    /**
     * @brief Subclasa 2: Trotineta electrica.
     */
    class ElectricScooter : public Vehicle {
    private:
        int m_maxSpeed; // km/h

    public:
        ElectricScooter(const char* model, int year, double batteryPercent, int maxSpeed);
        ElectricScooter(const ElectricScooter& rhs);
        ElectricScooter(ElectricScooter&& rhs) noexcept;

        ElectricScooter& operator=(const ElectricScooter& rhs);
        ElectricScooter& operator=(ElectricScooter&& rhs) noexcept;

        void start() const override;
        double calculateRange() const override;
        std::string getType() const override { return "ElectricScooter"; }
        void describe() const override;
    };

} // namespace Transport

#endif // ELECTRIC_SCOOTER_H
