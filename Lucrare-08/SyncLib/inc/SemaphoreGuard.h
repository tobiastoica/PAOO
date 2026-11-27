#ifndef SEMAPHORE_GUARD_H
#define SEMAPHORE_GUARD_H

#include <cstddef>
#include <semaphore>

namespace Concurrency {

    /**
     * @brief Wrapper RAII minimalist pentru std::counting_semaphore.
     * Apeleaza acquire() in constructor si release() automat in destructor.
     */
    template <std::ptrdiff_t MaxCount>
    class SemaphoreGuard {
    private:
        std::counting_semaphore<MaxCount>& m_sem;

    public:
        explicit SemaphoreGuard(std::counting_semaphore<MaxCount>& sem) : m_sem(sem) {
            m_sem.acquire();
        }

        ~SemaphoreGuard() {
            m_sem.release();
        }

        SemaphoreGuard(const SemaphoreGuard&) = delete;
        SemaphoreGuard& operator=(const SemaphoreGuard&) = delete;
    };

} // namespace Concurrency

#endif // SEMAPHORE_GUARD_H
