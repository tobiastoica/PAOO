#ifndef ITEM13_RESOURCE_MANAGEMENT_H
#define ITEM13_RESOURCE_MANAGEMENT_H

#include <iostream>
#include <memory>
#include <string>

namespace Item13 {

    /**
     * @brief Clasa simpla care simuleaza o resursa alocata pe heap.
     */
    class Investment {
    private:
        std::string m_name;
        double m_value;

    public:
        Investment(const std::string& name, double value);
        ~Investment();

        void print() const;
    };

    // Functie factory care intoarce un pointer raw catre resursa alocata dinamic
    Investment* createInvestment(const std::string& name, double value);

    void runDemo();

} // namespace Item13

#endif // ITEM13_RESOURCE_MANAGEMENT_H
