#include "Car.h"
#include <utility>

namespace Transport {

    Car::Car(const char* model, int year, double fuelLiters, int doors, double consumption)
        : Vehicle(model, year, fuelLiters),
          m_doors(doors),
          m_consumption(consumption) {}

    Car::Car(const Car& rhs)
        : Vehicle(rhs),
          m_doors(rhs.m_doors),
          m_consumption(rhs.m_consumption) {}

    Car::Car(Car&& rhs) noexcept
        : Vehicle(std::move(rhs)),
          m_doors(rhs.m_doors),
          m_consumption(rhs.m_consumption) {
        rhs.m_doors = 0;
        rhs.m_consumption = 0.0;
    }

    Car& Car::operator=(const Car& rhs) {
        if (this == &rhs) {
            return *this;
        }
        Vehicle::operator=(rhs);
        m_doors = rhs.m_doors;
        m_consumption = rhs.m_consumption;
        return *this;
    }

    Car& Car::operator=(Car&& rhs) noexcept {
        if (this == &rhs) {
            return *this;
        }
        Vehicle::operator=(std::move(rhs));
        m_doors = rhs.m_doors;
        m_consumption = rhs.m_consumption;
        rhs.m_doors = 0;
        rhs.m_consumption = 0.0;
        return *this;
    }

    void Car::start() const {
        std::cout << "    [Car] Motorul masinii " << getModel() << " a pornit!\n";
    }

    double Car::calculateRange() const {
        if (m_consumption <= 0.0) {
            return 0.0;
        }
        return (m_energy / m_consumption) * 100.0;
    }

    void Car::describe() const {
        std::cout << "    [Car::describe] " << *this
                  << " L, usi=" << m_doors
                  << ", consum=" << m_consumption << " L/100km\n";
    }

} // namespace Transport
