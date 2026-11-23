#include "ElectricScooter.h"
#include <utility>

namespace Transport {

    ElectricScooter::ElectricScooter(const char* model, int year, double batteryPercent, int maxSpeed)
        : Vehicle(model, year, batteryPercent),
          m_maxSpeed(maxSpeed) {}

    ElectricScooter::ElectricScooter(const ElectricScooter& rhs)
        : Vehicle(rhs),
          m_maxSpeed(rhs.m_maxSpeed) {}

    ElectricScooter::ElectricScooter(ElectricScooter&& rhs) noexcept
        : Vehicle(std::move(rhs)),
          m_maxSpeed(rhs.m_maxSpeed) {
        rhs.m_maxSpeed = 0;
    }

    ElectricScooter& ElectricScooter::operator=(const ElectricScooter& rhs) {
        if (this == &rhs) {
            return *this;
        }
        Vehicle::operator=(rhs);
        m_maxSpeed = rhs.m_maxSpeed;
        return *this;
    }

    ElectricScooter& ElectricScooter::operator=(ElectricScooter&& rhs) noexcept {
        if (this == &rhs) {
            return *this;
        }
        Vehicle::operator=(std::move(rhs));
        m_maxSpeed = rhs.m_maxSpeed;
        rhs.m_maxSpeed = 0;
        return *this;
    }

    void ElectricScooter::start() const {
        std::cout << "    [ElectricScooter] Trotineta " << getModel()
                  << " este pornita silentios!\n";
    }

    double ElectricScooter::calculateRange() const {
        // Presupunem ~0.45 km per 1% baterie
        return m_energy * 0.45;
    }

    void ElectricScooter::describe() const {
        std::cout << "    [ElectricScooter::describe] " << *this
                  << "%, viteza max=" << m_maxSpeed << " km/h\n";
    }

} // namespace Transport
