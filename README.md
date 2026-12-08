\# Hospital Patient Reception \& Queue Management System



\*\*Course:\*\* CF216 – Data Structures  

\*\*Language:\*\* C++  

\*\*Application:\*\* Console Application



\## Project Overview



The Hospital Patient Reception \& Queue Management System is a C++ console application designed to organize patient registration, doctor management, clinic assignments, and patient waiting queues.



The system focuses on administrative hospital reception operations.



\## Main Features



\- Add, search, update, delete, and display patient records.

\- Manage doctor records.

\- Assign doctors to predefined clinics.

\- Register and manage patient visits.

\- Track visit statuses: Waiting, Called, Completed, and Cancelled.

\- Manage independent waiting queues for each clinic.

\- Validate input and prevent duplicate IDs.

\- Prevent deletion of patients with active visits.



\## Data Structures



The project uses manually implemented data structures:



\- \*\*Patient Linked List:\*\* Stores patient records.

\- \*\*Hash Table with Separate Chaining:\*\* Supports patient lookup.

\- \*\*Doctor Linked List:\*\* Stores doctor records.

\- \*\*FIFO Queue:\*\* Manages waiting visits independently for each clinic.

\- \*\*Visit Linked List:\*\* Stores visit records.



\## Project Files



\- `main.cpp` – Main menu and application entry point.

\- `models.h` – Shared data structures.

\- `patient\_list.h/.cpp` – Patient management.

\- `hash\_table.h/.cpp` – Patient hash table.

\- `doctor\_list.h/.cpp` – Doctor management.

\- `clinic.h/.cpp` – Clinic representation.

\- `clinic\_manager.h/.cpp` – Doctor and clinic assignments.

\- `queue.h/.cpp` – Manual FIFO queue.

\- `visit\_manager.h/.cpp` – Visit management.

\- `test\_\*.cpp` – Individual component test files.

\- `docs/Time\_Space\_Complexity.md` – Complexity analysis.



\## Build and Run



Requires a C++17-compatible compiler such as GCC.



Compile the application using:



```bash

g++ -std=c++17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -O2 main.cpp patient\_list.cpp hash\_table.cpp doctor\_list.cpp clinic.cpp clinic\_manager.cpp queue.cpp visit\_manager.cpp -o HospitalSystem

```



Run on Windows:



```powershell

.\\HospitalSystem.exe

```



\## Testing



The repository includes individual test source files for:



\- Patient List

\- Hash Table

\- Doctor List

\- Queue

\- Clinic

\- Clinic Manager

\- Visit Manager

\- Visit Lifecycle



Each test can be compiled with its required implementation files and executed separately.



\## Documentation



See `docs/Time\_Space\_Complexity.md` for the time and space complexity analysis of the main data structures and operations.

