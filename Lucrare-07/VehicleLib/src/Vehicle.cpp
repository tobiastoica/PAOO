#include "Vehicle.h"
#include <cstring>

namespace Transport {

    char* Vehicle::copyCString(const char* src) {
        if (src == nullptr) {
            return nullptr;
        }
        char* copy = new char[std::strlen(src) + 1];
        std::strcpy(copy, src);
        return copy;
    }

    Vehicle::Vehicle(const char* model, int year, double energy)
        : m_model(copyCString(model != nullptr ? model : "Necunoscut")),
          m_year(year),
          m_energy(energy) {}

    Vehicle::Vehicle(const Vehicle& rhs)
        : m_model(copyCString(rhs.m_model)),
          m_year(rhs.m_year),
          m_energy(rhs.m_energy) {
        std::cout << "    [Vehicle::CopyCtor] Copiat: " << getModel() << "\n";
    }

    Vehicle::Vehicle(Vehicle&& rhs) noexcept
        : m_model(rhs.m_model),
          m_year(rhs.m_year),
          m_energy(rhs.m_energy) {
        rhs.m_model = nullptr;
        rhs.m_year = 0;
        rhs.m_energy = 0.0;
        std::cout << "    [Vehicle::MoveCtor] Mutat: " << getModel() << "\n";
    }

    Vehicle::~Vehicle() {
        delete[] m_model;
    }

    Vehicle& Vehicle::operator=(const Vehicle& rhs) {
        std::cout << "    [Vehicle::operator= (Copy)] " << getModel()
                  << " <- " << rhs.getModel() << "\n";
        if (this == &rhs) {
            return *this;
        }

        char* newModel = copyCString(rhs.m_model);
        delete[] m_model;
        m_model = newModel;
        m_year = rhs.m_year;
        m_energy = rhs.m_energy;
        return *this;
    }

    Vehicle& Vehicle::operator=(Vehicle&& rhs) noexcept {
        std::cout << "    [Vehicle::operator= (Move)] " << getModel()
                  << " <- " << rhs.getModel() << "\n";
        if (this == &rhs) {
            return *this;
        }

        delete[] m_model;
        m_model = rhs.m_model;
        m_year = rhs.m_year;
        m_energy = rhs.m_energy;

        rhs.m_model = nullptr;
        rhs.m_year = 0;
        rhs.m_energy = 0.0;
        return *this;
    }

    Vehicle& Vehicle::operator+=(double amount) {
        m_energy += amount;
        if (m_energy > Utils::MAX_ENERGY) {
            m_energy = Utils::MAX_ENERGY;
        }
        return *this;
    }

    bool Vehicle::operator==(const Vehicle& rhs) const {
        if (m_year != rhs.m_year) {
            return false;
        }
        if (m_model == nullptr && rhs.m_model == nullptr) {
            return true;
        }
        if (m_model == nullptr || rhs.m_model == nullptr) {
            return false;
        }
        return std::strcmp(m_model, rhs.m_model) == 0;
    }

    std::ostream& operator<<(std::ostream& os, const Vehicle& v) {
        os << "[" << v.getType() << "] " << v.getModel()
           << " (" << v.m_year << "), energie: " << v.m_energy;
        return os;
    }

    void Vehicle::describe() const {
        std::cout << "    [Vehicle::describe] " << *this << "\n";
    }

    namespace Utils {
        void printSummary(const IDrivable& item) {
            std::cout << "    [Utils::printSummary] Tip=" << item.getType()
                      << ", Autonomie estimata=" << item.calculateRange() << " km\n";
        }
    } // namespace Utils

} // namespace Transport
