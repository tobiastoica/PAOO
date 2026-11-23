#ifndef VEHICLE_H
#define VEHICLE_H

#include "IDrivable.h"
#include <iostream>
#include <string>

namespace Transport {

    /**
     * @brief Clasa de baza care implementeaza interfata IDrivable
     * si gestioneaza un sir de caractere alocat dinamic (char* m_model).
     */
    class Vehicle : public IDrivable {
    protected:
        char* m_model;
        int m_year;
        double m_energy; // Litri combustibil sau procente baterie

        static char* copyCString(const char* src);

    public:
        Vehicle(const char* model, int year, double energy);
        Vehicle(const Vehicle& rhs);
        Vehicle(Vehicle&& rhs) noexcept;
        virtual ~Vehicle();

        // Operatori de atribuire obligatorii: copy + move assignment
        Vehicle& operator=(const Vehicle& rhs);
        Vehicle& operator=(Vehicle&& rhs) noexcept;

        // Alti operatori supraincarcati
        Vehicle& operator+=(double amount);
        bool operator==(const Vehicle& rhs) const;
        friend std::ostream& operator<<(std::ostream& os, const Vehicle& v);

        // Functie virtuala cu implementare implicita
        virtual void describe() const;

        const char* getModel() const { return m_model != nullptr ? m_model : "(mutat)"; }
        int getYear() const { return m_year; }
        double getEnergy() const { return m_energy; }
    };

    namespace Utils {
        const double MAX_ENERGY = 100.0;
        void printSummary(const IDrivable& item);
    } // namespace Utils

} // namespace Transport

#endif // VEHICLE_H
