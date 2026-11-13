#include "Item14_CopyingBehavior.h"
#include <utility>

namespace Item14 {

    void lock(Mutex* pm) {
        if (pm != nullptr) {
            pm->locked = true;
            std::cout << "    [Mutex] LOCK pe '" << pm->name << "'\n";
        }
    }

    void unlock(Mutex* pm) {
        if (pm != nullptr) {
            pm->locked = false;
            std::cout << "    [Mutex] UNLOCK pe '" << pm->name << "'\n";
        }
    }

    // --- Strategia 1: Interzicerea copierii ---
    LockUncopyable::LockUncopyable(Mutex* pm) : m_mutexPtr(pm) {
        lock(m_mutexPtr);
    }

    LockUncopyable::~LockUncopyable() {
        unlock(m_mutexPtr);
    }

    // --- Strategia 2: Numararea referintelor ---
    LockRefCounted::LockRefCounted(Mutex* pm)
        : m_mutexPtr(pm, unlock) {
        lock(m_mutexPtr.get());
    }

    // --- Strategia 3: Copierea resursei (Deep Copy) ---
    DeepCopyResource::DeepCopyResource(std::size_t size, int initVal)
        : m_data(size > 0 ? new int[size] : nullptr), m_size(size) {
        for (std::size_t i = 0; i < m_size; ++i) {
            m_data[i] = initVal;
        }
    }

    DeepCopyResource::DeepCopyResource(const DeepCopyResource& rhs)
        : m_data(rhs.m_size > 0 ? new int[rhs.m_size] : nullptr), m_size(rhs.m_size) {
        for (std::size_t i = 0; i < m_size; ++i) {
            m_data[i] = rhs.m_data[i];
        }
    }

    DeepCopyResource& DeepCopyResource::operator=(const DeepCopyResource& rhs) {
        if (this == &rhs) {
            return *this;
        }

        int* newData = rhs.m_size > 0 ? new int[rhs.m_size] : nullptr;
        for (std::size_t i = 0; i < rhs.m_size; ++i) {
            newData[i] = rhs.m_data[i];
        }

        delete[] m_data;
        m_data = newData;
        m_size = rhs.m_size;
        return *this;
    }

    DeepCopyResource::~DeepCopyResource() {
        delete[] m_data;
    }

    void DeepCopyResource::set(std::size_t idx, int val) {
        if (idx < m_size) {
            m_data[idx] = val;
        }
    }

    void DeepCopyResource::print(const std::string& label) const {
        std::cout << "    [" << label << "] adresa=" << m_data << ", valori=[";
        for (std::size_t i = 0; i < m_size; ++i) {
            std::cout << m_data[i] << (i + 1 < m_size ? ", " : "");
        }
        std::cout << "]\n";
    }

    // --- Strategia 4: Transferul proprietatii ---
    LockTransferable::LockTransferable(Mutex* pm) : m_mutexPtr(pm) {
        lock(m_mutexPtr);
    }

    LockTransferable::~LockTransferable() {
        unlock(m_mutexPtr); // unlock ignora nullptr in siguranta
    }

    LockTransferable::LockTransferable(LockTransferable&& rhs) noexcept
        : m_mutexPtr(rhs.m_mutexPtr) {
        rhs.m_mutexPtr = nullptr;
    }

    LockTransferable& LockTransferable::operator=(LockTransferable&& rhs) noexcept {
        if (this == &rhs) {
            return *this;
        }
        unlock(m_mutexPtr);
        m_mutexPtr = rhs.m_mutexPtr;
        rhs.m_mutexPtr = nullptr;
        return *this;
    }

    void runDemo() {
        std::cout << "\n--- DEMONSTRATIE ITEM 14: Comportamentul la copiere in clasele RAII ---\n";

        std::cout << "\n1. Strategia 1 - Interzicerea copierii (= delete):\n";
        Mutex m1("M_Uncopyable");
        {
            LockUncopyable lock1(&m1);
            // LockUncopyable lock2(lock1); // Eroare la compilare!
        }

        std::cout << "\n2. Strategia 2 - Numararea referintelor (shared_ptr + custom deleter):\n";
        Mutex m2("M_RefCounted");
        {
            LockRefCounted lockA(&m2);
            std::cout << "    useCount initial: " << lockA.useCount() << "\n";
            {
                LockRefCounted lockB(lockA);
                std::cout << "    useCount dupa copiere: " << lockA.useCount() << "\n";
            } // lockB distrus -> unlock NU se apeleaza inca
            std::cout << "    useCount dupa distrugerea lui lockB: " << lockA.useCount() << "\n";
        } // lockA distrus -> acum se apeleaza unlock

        std::cout << "\n3. Strategia 3 - Copierea profunda a resursei (Deep Copy):\n";
        DeepCopyResource r1(3, 10);
        DeepCopyResource r2 = r1;
        r2.set(0, 99);
        r1.print("r1 (original)");
        r2.print("r2 (copie modificata)");

        std::cout << "\n4. Strategia 4 - Transferul proprietatii (Move semantics):\n";
        Mutex m3("M_Transferable");
        {
            LockTransferable t1(&m3);
            LockTransferable t2 = std::move(t1);
            std::cout << "    t1 detine resursa? " << (t1.hasResource() ? "Da" : "Nu") << "\n";
            std::cout << "    t2 detine resursa? " << (t2.hasResource() ? "Da" : "Nu") << "\n";
        } // doar t2 mai apeleaza unlock
    }

} // namespace Item14
