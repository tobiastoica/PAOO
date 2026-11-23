#ifndef IDRIVABLE_H
#define IDRIVABLE_H

#include <string>

namespace Transport {

    /**
     * @brief Interfata pura (clasa abstracta cu metode pur virtuale).
     */
    class IDrivable {
    public:
        virtual ~IDrivable() = default;

        virtual void start() const = 0;
        virtual double calculateRange() const = 0;
        virtual std::string getType() const = 0;
    };

} // namespace Transport

#endif // IDRIVABLE_H
