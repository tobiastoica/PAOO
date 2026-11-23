# Lucrare 7 + Temă: Operatori, Moștenire, Interfețe și Namespaces

## Cerințe
Proiectarea unei aplicații demonstrative în C++ care să abordeze:
1. **Supraîncărcarea operatorilor** (obligatoriu pentru operatorul de atribuire: *copy assignment* și *move assignment*, plus operatori auxiliari precum `+=`, `==`, `<<`).
2. **Moștenire, funcții virtuale, funcții pur virtuale, interfețe** (minim 2 subclase: `Car` și `ElectricScooter`).
3. **Namespaces** (`Transport` și `Transport::Utils`).
4. **Structură multi-proiect cu CMake** (bibliotecă statică `VehicleLib` + aplicație executabilă `lucrare7_app`).

## Structura Proiectului
```
Lucrare-07/
├── CMakeLists.txt
├── VehicleLib/
│   ├── CMakeLists.txt
│   ├── inc/
│   │   ├── IDrivable.h         # Interfață pură (funcții pur virtuale)
│   │   ├── Vehicle.h           # Clasa de bază + namespace Transport::Utils
│   │   ├── Car.h               # Subclasa 1
│   │   └── ElectricScooter.h   # Subclasa 2
│   └── src/
│       ├── Vehicle.cpp
│       ├── Car.cpp
│       └── ElectricScooter.cpp
└── App/
    ├── CMakeLists.txt
    └── src/
        └── main.cpp            # Demonstrații și testare polimorfică
```

## Concepte Cheie Implementate
* **Interfață și Funcții Pur Virtuale (`IDrivable`):** Definește contractul comun (`start()`, `calculateRange()`, `getType()`) fără implementare și cu destructor virtual.
* **Moștenire și Polimorfism (`Vehicle`, `Car`, `ElectricScooter`):** Subclasele suprascriu metodele pur virtuale și metoda virtuală `describe()`, fiind manipulate polimorfic prin pointeri `Vehicle*` și referințe `IDrivable&`.
* **Copy & Move Assignment (`operator=`):** `Vehicle` gestionează un `char* m_model` pe heap (deep copy la copy assignment, transfer de pointer și anulare sursă la move assignment), iar subclasele delegă explicit către `Vehicle::operator=`.
* **Namespaces:** Toate clasele sunt încapsulate în `namespace Transport`, iar funcțiile utilitare în `namespace Transport::Utils`.

## Compilare și Rulare
```bash
cmake -B build
cmake --build build
./build/App/lucrare7_app
```
