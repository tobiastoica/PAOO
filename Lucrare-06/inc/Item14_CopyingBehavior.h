#ifndef ITEM14_COPYING_BEHAVIOR_H
#define ITEM14_COPYING_BEHAVIOR_H

#include <cstddef>
#include <iostream>
#include <memory>
#include <string>

namespace Item14 {

    // Simulare simpla a unei resurse de tip Mutex
    struct Mutex {
        std::string name;
        bool locked;

        explicit Mutex(const std::string& n) : name(n), locked(false) {}
    };

    void lock(Mutex* pm);
    void unlock(Mutex* pm);

    /**
     * @brief Strategia 1: Interzicerea copierii (Prohibit copying).
     * Potrivita pentru resurse unice precum un Lock pe Mutex.
     */
    class LockUncopyable {
    private:
        Mutex* m_mutexPtr;

    public:
        explicit LockUncopyable(Mutex* pm);
        ~LockUncopyable();

        LockUncopyable(const LockUncopyable&) = delete;
        LockUncopyable& operator=(const LockUncopyable&) = delete;
    };

    /**
     * @brief Strategia 2: Numararea referintelor (Reference counting).
     * Foloseste std::shared_ptr cu deleter custom (unlock).
     */
    class LockRefCounted {
    private:
        std::shared_ptr<Mutex> m_mutexPtr;

    public:
        explicit LockRefCounted(Mutex* pm);
        long useCount() const { return m_mutexPtr.use_count(); }
    };

    /**
     * @brief Strategia 3: Copierea resursei subiacente (Deep copy).
     * Fiecare copie primeste propriul buffer alocat pe heap.
     */
    class DeepCopyResource {
    private:
        int* m_data;
        std::size_t m_size;

    public:
        explicit DeepCopyResource(std::size_t size, int initVal = 0);
        DeepCopyResource(const DeepCopyResource& rhs);
        DeepCopyResource& operator=(const DeepCopyResource& rhs);
        ~DeepCopyResource();

        void set(std::size_t idx, int val);
        void print(const std::string& label) const;
    };

    /**
     * @brief Strategia 4: Transferul proprietatii resursei (Transfer ownership).
     * Copierea este interzisa, dar mutarea transfera pointerul catre noul obiect.
     */
    class LockTransferable {
    private:
        Mutex* m_mutexPtr;

    public:
        explicit LockTransferable(Mutex* pm);
        ~LockTransferable();

        LockTransferable(const LockTransferable&) = delete;
        LockTransferable& operator=(const LockTransferable&) = delete;

        LockTransferable(LockTransferable&& rhs) noexcept;
        LockTransferable& operator=(LockTransferable&& rhs) noexcept;

        bool hasResource() const { return m_mutexPtr != nullptr; }
    };

    void runDemo();

} // namespace Item14

#endif // ITEM14_COPYING_BEHAVIOR_H
