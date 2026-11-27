# Lucrare 8 + Temă: Concurență, RAII și Smart Pointers

## Cerințe
Proiectarea unei aplicații demonstrative în C++ care să evidențieze:
1. **Fire de execuție și semafoare** (`std::thread` și `std::counting_semaphore`).
2. **Mutex-uri și semafoare RAII** (`std::lock_guard<std::mutex>` și clasa `SemaphoreGuard`).
3. **Pointeri RAII / Smart Pointers** (`std::unique_ptr`, `std::shared_ptr`, `std::weak_ptr`).
4. **Build cu CMake** (bibliotecă statică `SyncLib` + aplicație `lucrare8_app`).

## Structura Proiectului
```
Lucrare-08/
├── CMakeLists.txt
├── SyncLib/
│   ├── CMakeLists.txt
│   ├── inc/
│   │   ├── SemaphoreGuard.h    # Wrapper RAII pentru semafor
│   │   ├── ChargeJob.h         # Entitate gestionata prin unique_ptr
│   │   └── ChargingStation.h   # Statie cu 2 sloturi si mutex RAII
│   └── src/
│       └── ChargingStation.cpp
└── App/
    ├── CMakeLists.txt
    └── src/
        └── main.cpp            # Simulare cu 5 thread-uri si weak_ptr
```

## Concepte Cheie Implementate
* **Fire de execuție & Semafoare:** 5 fire de execuție (`std::thread`) concurează pentru 2 locuri de încărcare controlate de `std::counting_semaphore<2>`.
* **Mutex & Semafor RAII:**
  * `std::lock_guard<std::mutex>` protejează accesul concurent la `std::cout` și la contorul `m_completedCount`.
  * `SemaphoreGuard` apelează `acquire()` în constructor și `release()` garantat în destructor la ieșirea din scope.
* **Smart Pointers:**
  * `std::unique_ptr<ChargeJob>` asigură proprietate exclusivă asupra fiecărei cereri și transfer prin `std::move`.
  * `std::shared_ptr<ChargingStation>` permite partajarea în siguranță a stației între thread-uri.
  * `std::weak_ptr<ChargingStation>` observă starea stației fără a-i prelungi durata de viață (`observer.expired()` devine `true` după eliberare).

## Compilare și Rulare
```bash
cmake -B build
cmake --build build
./build/App/lucrare8_app
```
