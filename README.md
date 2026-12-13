# Hospital Patient Reception & Queue Management System

**Course:** CF216 – Data Structures  
**Language:** C++  
**Application:** Console Application

## Team Members

1. Thomas Adel — 25030336
2. Ahmed Abd El Maqsoud — 25030502
3. Hady Shaaban — 25030521
4. Hazem Salah Kamel — 25030013

## Project Overview

The Hospital Patient Reception & Queue Management System is a C++ console application designed to organize patient registration, doctor management, clinic assignments, and patient waiting queues.

The system focuses on administrative hospital reception operations.

## Main Features

- Add, search, update, delete, and display patient records.
- Manage doctor records.
- Assign doctors to predefined clinics.
- Register and manage patient visits.
- Track visit statuses: Waiting, Called, Completed, and Cancelled.
- Manage independent waiting queues for each clinic.
- Validate input and prevent duplicate IDs.
- Prevent deletion of patients with active visits.

## Data Structures

The project uses manually implemented data structures:

- **Patient Linked List:** Stores patient records.
- **Hash Table with Separate Chaining:** Supports patient lookup.
- **Doctor Linked List:** Stores doctor records.
- **FIFO Queue:** Manages waiting visits independently for each clinic.
- **Visit Linked List:** Stores visit records.

## Project Files

- `main.cpp` – Main menu and application entry point.
- `models.h` – Shared data structures.
- `patient_list.h/.cpp` – Patient management.
- `hash_table.h/.cpp` – Patient hash table.
- `doctor_list.h/.cpp` – Doctor management.
- `clinic.h/.cpp` – Clinic representation.
- `clinic_manager.h/.cpp` – Doctor and clinic assignments.
- `queue.h/.cpp` – Manual FIFO queue.
- `visit_manager.h/.cpp` – Visit management.
- `test_*.cpp` – Individual component test files.
- `docs/Time_Space_Complexity.md` – Complexity analysis.

## Build and Run

Requires a C++17-compatible compiler such as GCC.

Compile the application using:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -O2 main.cpp patient_list.cpp hash_table.cpp doctor_list.cpp clinic.cpp clinic_manager.cpp queue.cpp visit_manager.cpp -o HospitalSystem
```

Run on Windows:

```powershell
.\HospitalSystem.exe
```

## Testing

The repository includes individual test source files for:

- Patient List
- Hash Table
- Doctor List
- Queue
- Clinic
- Clinic Manager
- Visit Manager
- Visit Lifecycle

Each test can be compiled with its required implementation files and executed separately.

## Documentation

See `docs/Time_Space_Complexity.md` for the time and space complexity analysis of the main data structures and operations.

## Project Deliverables

- [Academic project report (PDF)](deliverables/Hospital_Patient_Reception_Project_Report.pdf)
- [Project presentation (PowerPoint)](deliverables/Hospital_Patient_Reception_Presentation.pptx)
- [Public repository link](URL.txt)
