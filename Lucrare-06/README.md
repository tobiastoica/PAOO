# Lucrare 6: Effective C++ (Items 13, 14)

## Cerințe
Implementarea unui proiect C++ care acoperă principalele probleme descrise în următoarele item-uri din cartea **Effective C++** de Scott Meyers:
* **Item 13:** *Use objects to manage resources.*
* **Item 14:** *Think carefully about copying behavior in resource-managing classes.*

## Structura Proiectului
```
Lucrare-06/
├── CMakeLists.txt                      # Configurare CMake
├── inc/
│   ├── Item13_ResourceManagement.h     # Declarații Item 13
│   └── Item14_CopyingBehavior.h        # Declarații Item 14
└── src/
    ├── Item13_ResourceManagement.cpp   # Implementare Item 13
    ├── Item14_CopyingBehavior.cpp      # Implementare Item 14
    └── main.cpp                        # Punctul de intrare și demonstrații
```

## Concepte Abordate în Detaliu

### Item 13: Folosirea obiectelor pentru managementul resurselor (RAII)
* **Problema pointerilor raw:** Dacă o funcție alocă o resursă (`createInvestment()`) și are un `return` prematur sau o excepție înainte de `delete`, apare o scurgere de memorie (memory leak).
* **Soluția RAII (*Resource Acquisition Is Initialization*):** Resursa este plasată imediat într-un obiect care o eliberează automat în destructor la ieșirea din scope:
  * `std::unique_ptr`: proprietate exclusivă asupra resursei; nu poate fi copiat, doar mutat prin `std::move`.
  * `std::shared_ptr`: *Reference-Counting Smart Pointer (RCSP)* — permite partajarea resursei și o eliberează automat când ultimul proprietar dispare (`use_count() == 0`).

### Item 14: Comportamentul la copiere în clasele ce gestionează resurse
Când o clasă RAII gestionează o resursă care nu este doar memorie simplă (de ex. un mutex), trebuie ales explicit comportamentul la copiere dintre 4 opțiuni:
1. **Interzicerea copierii (`= delete`):** Potrivită când copierea nu are sens logic (ex. `LockUncopyable`).
2. **Numărarea referințelor (`std::shared_ptr` cu custom deleter):** Păstrează resursa blocată până când ultimul obiect care o referă este distrus (`LockRefCounted`).
3. **Copierea resursei subiacente (*Deep Copy*):** Fiecare copie primește propriul bloc de memorie alocat pe heap (`DeepCopyResource`).
4. **Transferul proprietății (*Move Semantics*):** Copierea este interzisă, iar mutarea transferă pointerul resursei și setează sursa pe `nullptr` (`LockTransferable`).

## Compilare și Rulare
```bash
cmake -B build
cmake --build build
./build/lucrare6_effective_cpp
```
