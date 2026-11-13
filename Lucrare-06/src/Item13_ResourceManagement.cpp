#include "Item13_ResourceManagement.h"
#include <utility>

namespace Item13 {

    Investment::Investment(const std::string& name, double value)
        : m_name(name), m_value(value) {
        std::cout << "    [Investment] Alocat: " << m_name << " (" << m_value << " RON)\n";
    }

    Investment::~Investment() {
        std::cout << "    [Investment] Eliberat: " << m_name << "\n";
    }

    void Investment::print() const {
        std::cout << "    [Investment] " << m_name << " -> valoare: " << m_value << " RON\n";
    }

    Investment* createInvestment(const std::string& name, double value) {
        return new Investment(name, value);
    }

    // Exemplu cu risc de memory leak daca functia iese devreme inainte de delete
    static void rawPointerDemo(bool earlyReturn) {
        Investment* pInv = createInvestment("Actiuni_Raw", 1000.0);
        pInv->print();

        if (earlyReturn) {
            std::cout << "    [Raw Pointer] Return prematur simulat! In cod real fara delete aici ar aparea leak.\n";
            delete pInv; // Eliberam explicit in demo ca sa pastram programul curat
            return;
        }

        delete pInv;
    }

    // Cu unique_ptr, resursa este eliberata automat la iesirea din scope (inclusiv la early return)
    static void uniquePtrDemo(bool earlyReturn) {
        std::unique_ptr<Investment> pInv1(createInvestment("Obligatiuni_Unique", 2500.0));
        pInv1->print();

        if (earlyReturn) {
            std::cout << "    [unique_ptr] Return prematur! Destructorul elibereaza automat resursa.\n";
            return;
        }

        // Transfer de proprietate cu std::move (unique_ptr nu poate fi copiat)
        std::unique_ptr<Investment> pInv2 = std::move(pInv1);
        std::cout << "    [unique_ptr] Dupa std::move, pInv1 este "
                  << (pInv1 == nullptr ? "nullptr" : "valid") << "\n";
        pInv2->print();
    }

    // Cu shared_ptr (RCSP), resursa este eliberata cand ultimul proprietar iese din scope
    static void sharedPtrDemo() {
        std::shared_ptr<Investment> pInv1(createInvestment("Fond_Shared", 5000.0));
        std::cout << "    [shared_ptr] use_count initial: " << pInv1.use_count() << "\n";

        {
            std::shared_ptr<Investment> pInv2 = pInv1;
            std::cout << "    [shared_ptr] use_count dupa copiere: " << pInv1.use_count() << "\n";
            pInv2->print();
        } // pInv2 iese din scope, dar resursa ramane activa

        std::cout << "    [shared_ptr] use_count dupa iesirea lui pInv2: " << pInv1.use_count() << "\n";
    } // pInv1 iese din scope -> use_count devine 0 -> resursa este eliberata

    void runDemo() {
        std::cout << "\n--- DEMONSTRATIE ITEM 13: Folosirea obiectelor pentru managementul resurselor (RAII) ---\n";

        std::cout << "\n1. Pointer raw vs gestionare manuala:\n";
        rawPointerDemo(true);

        std::cout << "\n2. std::unique_ptr (proprietate exclusiva, RAII):\n";
        uniquePtrDemo(true);
        uniquePtrDemo(false);

        std::cout << "\n3. std::shared_ptr (RCSP - numarare de referinte):\n";
        sharedPtrDemo();
    }

} // namespace Item13
