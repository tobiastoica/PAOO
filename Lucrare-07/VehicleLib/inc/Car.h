#ifndef CAR_H
#define CAR_H

#include "Vehicle.h"

namespace Transport {

    /**
     * @brief Subclasa 1: Masina cu combustibil lichid.
     */
    class Car : public Vehicle {
    private:
        int m_doors;
        double m_consumption; // Litri / 100 km

    public:
        Car(const char* model, int year, double fuelLiters, int doors, double consumption);
        Car(const Car& rhs);
        Car(Car&& rhs) noexcept;

        Car& operator=(const Car& rhs);
        Car& operator=(Car&& rhs) noexcept;

        void start() const override;
        double calculateRange() const override;
        std::string getType() const override { return "Car"; }
        void describe() const override;
    };

} // namespace Transport

#endif // CAR_H
