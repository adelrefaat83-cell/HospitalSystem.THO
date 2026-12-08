# CF216 Hospital Patient Reception & Queue Management System
## Time and Space Complexity

This document describes the current C++ implementations in `patient_list.*`, `hash_table.*`, `queue.*`, `doctor_list.*`, `clinic.*`, `clinic_manager.*`, `visit_manager.*`, `models.h`, and `main.cpp`. It analyzes the code as written; it does not assume that a data structure is more efficient than its implementation.

## Notation and assumptions

| Symbol | Meaning |
|---|---|
| `P` | Number of patient records in `PatientList` |
| `B` | Number of hash buckets; fixed at 101 in `HashTable` |
| `α` | Hash load factor, `P / B` (the hash index normally has one entry per patient) |
| `D` | Number of doctor records |
| `V` | Number of visit records retained in `VisitManager` |
| `Q` | Number of visit IDs currently stored in the two clinic queues in total, including canceled/stale entries not yet popped |
| `L` | Number of characters in a string being copied, compared, parsed, or printed; use the relevant string length or total output length |
| `k` | Number of queue entries popped while searching for the next valid waiting visit |

Assume linked-list pointer operations, integer comparisons, and fixed-size `Patient`, `Doctor`, and `Visit` field operations take constant time. `std::string` copies and output are not constant in the string length: include `O(L)` for such work where relevant. Space counts are auxiliary/application data structure storage and exclude the executable, input stream internals, and output buffering. No input-size limits are imposed by these classes.

For the hash table, **average-case** bounds assume reasonably uniform distribution of IDs over the 101 buckets. The implementation does not resize or rehash, so a long chain remains possible. Worst-case bounds therefore account for all patient entries landing in one bucket. Since `B=101` is a fixed constant, `O(B+P)` simplifies to `O(P)` when `P` is the growing input size.

## Data structures and operations

### PatientList — singly linked list

Each patient is stored in one node at the head of the list. IDs are checked for uniqueness by scanning the list. The hash table stores non-owning pointers to these patient records.

| Operation | Time | Reason |
|---|---:|---|
| Constructor | `O(1)` | Sets `head` to null. |
| `findPatient` | `O(P)` worst; `O(1)` best | May scan every node; a head match is constant. |
| `addPatient` | `O(P + L)` worst | Validates and searches for a duplicate (`O(P)`), then allocates and copies patient strings (`O(L)`). Head insertion itself is `O(1)`. |
| `updatePatient` | `O(P + L)` worst | Finds the record, then assigns its strings. If string lengths are treated as bounded, this is `O(P)`. |
| `deletePatient` | `O(P)` worst | Searches for the target and unlinks one node. |
| `displayPatients` | `O(P + output)` | Visits each node and prints its fields; output includes string lengths. |
| Destructor | `O(P + cleanup)` | Deletes every node; string cleanup is proportional to stored string data. |

Auxiliary space is `O(1)` per operation, excluding the list itself. Stored space is `O(P + patient text)`.

### HashTable — fixed array with separate chaining

There are 101 bucket heads. Each occupied entry is a separately allocated node holding a non-owning `Patient*`. The hash function is `id % 101`; insertion checks duplicates by searching the selected bucket, then inserts at its head.

| Operation | Average time | Worst time | Reason |
|---|---:|---:|---|
| Constructor | `O(B)` = `O(1)` here | same | Initializes all 101 bucket pointers. |
| `search` | `O(1 + α)` | `O(P)` | Scans one chain; the whole table may form one chain. |
| `insert` | `O(1 + α)` | `O(P)` | Duplicate search plus constant-time chain-head insertion. |
| `remove` | `O(1 + α)` | `O(P)` | Scans a chain, then unlinks one hash node. |
| `display` | `O(B + P)` | `O(B + P)` | Scans every bucket and every hash node. With fixed `B`, this is `O(P)`. |
| Destructor | `O(B + P)` | `O(B + P)` | Visits buckets and deletes hash nodes, not patient records. |

The table uses `O(B + P)` space, hence `O(P)` for fixed `B=101`. Its nodes do not own patient data; `PatientList` owns those records. There is no resizing, so average `O(1)` search/insert is conditional on distribution and should not be stated as a worst-case guarantee.

### Queue — singly linked FIFO with front and rear pointers

Each queue node stores one visit ID. Both ends are retained, making ordinary queue-end operations independent of queue length.

| Operation | Time | Reason |
|---|---:|---|
| Constructor, `isEmpty`, `peek` | `O(1)` | Pointer check or front read. |
| `enqueue` | `O(1)` | Allocates one node and links it at `rear`; rejects nonpositive IDs in constant time. |
| `dequeue` | `O(1)` | Removes `front`, updates `rear` when the last node is removed. |
| `display` | `O(Qᵢ + output)` | Traverses the selected clinic queue. |
| Destructor | `O(Qᵢ)` | Dequeues and deletes each remaining node. |

Here `Qᵢ` is the number of entries in one clinic queue. Queue storage is `O(Qᵢ)`; enqueue/dequeue use `O(1)` additional space.

### DoctorList — singly linked list

The implementation stores doctors at the head and uses a linear scan to enforce unique IDs. It does not maintain a doctor hash index.

| Operation | Time | Reason |
|---|---:|---|
| Constructor | `O(1)` | Initializes `head`. |
| `findDoctor` | `O(D)` worst; `O(1)` best | Scans up to all doctor nodes. |
| `addDoctor` | `O(D + L)` worst | Validates and checks duplicate IDs, then allocates/copies the doctor. |
| `updateDoctor` | `O(D + L)` worst | Finds by ID and assigns the name. |
| `deleteDoctor` | `O(D)` worst | Searches and unlinks the matching node. |
| `displayDoctors` | `O(D + output)` | Visits and prints all doctor records. |
| Destructor | `O(D + cleanup)` | Deletes every doctor node and its stored string. |

Stored space is `O(D + doctor text)`; operations use `O(1)` auxiliary space.

### Clinic and ClinicManager

A `Clinic` holds scalar clinic/doctor IDs, a name, and one linked `Queue`. A `ClinicManager` contains exactly two clinic objects (IDs 1 and 2) as direct members; it does not search a dynamic clinic collection.

- Clinic ID/name/doctor getters, doctor assignment, queue empty/peek/enqueue/dequeue wrappers: `O(1)` excluding string copy in `getName` (`O(L)`). Queue insertion/removal is `O(1)`.
- `ClinicManager::getClinic`, `clinicExists`, and clinic selection: `O(1)` because there are exactly two explicit ID checks.
- `assignDoctor`: `O(D)` worst due to `DoctorList::findDoctor`; all clinic validation and assignment checks are `O(1)`.
- `enqueueVisit` and `callNextVisit`: `O(1)` at this layer, plus the queue operation (`O(1)`).
- `displayClinics`: `O(1 + clinic-name/output)` because it prints exactly two clinics; `displayAllQueues`: `O(Q + output)` across both queues.

Clinic manager storage is `O(1)` for the two clinic objects plus queue nodes `O(Q)`. Clinic names contribute their string storage.

### VisitManager — singly linked list

Every registered visit is kept in a head-inserted linked list, including completed and canceled visits. `findVisit` is a linear scan. Canceling a visit only changes its status; the ID remains in the clinic queue until `callNextPatient` dequeues it or it is otherwise consumed.

| Operation | Time | Reason |
|---|---:|---|
| Constructor | `O(1)` | Sets head and the first ID. |
| `findVisit` | `O(V)` worst; `O(1)` best | May scan every retained visit. |
| `registerVisit` | Average `O(1 + α)`, worst `O(P)`, plus `O(1)` | Checks patient existence through the hash table, checks one of two clinics, then inserts a visit node and enqueues its ID. Does not scan the visit list for duplicates. |
| `completeVisit` / `cancelVisit` | `O(V)` worst | Linear lookup followed by constant-time status validation/change. |
| `hasActiveVisitForPatient` | `O(V)` worst | Scans retained visits until it finds a Waiting or Called visit for that patient. |
| `displayVisits` | `O(V + output)` | Visits and prints every retained visit. |
| Destructor | `O(V)` | Deletes all visit nodes. |
| `callNextPatient` | `O(kV + k)` worst-case work for this call | Pops up to `k` queue IDs. For each popped entry it calls `findVisit` (`O(V)` worst) and checks clinic/status. If no usable entry remains, all entries examined are discarded. This is `O(kV)` worst, with `k ≤ Qᵢ`; a valid first entry costs `O(V)` worst. |

The average cost of `registerVisit` assumes the patient hash lookup’s uniform-distribution condition; its worst case is `O(P)`. Visit storage is `O(V)` plus fixed-size fields. One `callNextPatient` call uses `O(1)` extra space; it does not allocate a temporary collection.

## Whole-program storage

At a point in execution, application storage is:

- Patient records and list nodes: `O(P + patient text)`.
- Hash bucket array and hash nodes: `O(B + P)` (the patient pointers alias the records above; they are not extra patient copies).
- Doctor records and nodes: `O(D + doctor text)`.
- Visit records and nodes: `O(V)`.
- Queue nodes: `O(Q)` where `Q` counts IDs still queued, including canceled entries awaiting removal. Queue IDs are copies, not `Visit` objects.
- Clinic manager: two clinic objects, `O(1)`, plus their queue/name storage.

Combined: `O(B + P + D + V + Q + text)`, simplifying to `O(P + D + V + Q + text)` because `B=101` is fixed. In normal operation each successful registration creates one queue entry, and each queue entry is popped at most once; therefore `Q` is no greater than the number of successful visits registered over the run, and usually `Q ≤ V`. The relation is described in terms of the implementation’s counters: canceled visits remain queued until popped, and all visit records remain in `VisitManager` after completion/cancellation.

The menu loop itself retains a constant number of local scalar values and references, aside from input strings. A full interactive run has no finite time bound independent of user input: it repeats until exit. Per action, use the operation bounds above. `readInt` parses a line in time proportional to the line length; text input stores `O(L)` characters.

## Viva-ready explanation for four members

No member names or formal role assignments are present in the source, so these are four suggested speaking parts. Each person can present the relevant implementation and one key worst-case caveat.

### Member 1 — Patient records and index

“Patient records are owned by a singly linked list. Searching, updating, deleting, or checking duplicates for insertion can take `O(P)` in the worst case because we may scan every patient. The hash table speeds up patient ID lookup on average: it has 101 buckets and separate chains, so average search is `O(1+α)` under a good ID distribution. Its worst case is still `O(P)` because there is no resizing and all IDs could collide. The hash nodes only point to patient records; they do not own a second copy.”

### Member 2 — Doctors and clinics

“Doctors are stored in another singly linked list, so finding a doctor or checking a duplicate ID is `O(D)` worst case. There are exactly two clinics stored directly in the manager, so selecting a clinic by ID is `O(1)`. Assigning a doctor takes `O(D)` because the manager first searches the doctor list. Each clinic owns a linked FIFO queue with front and rear pointers, so enqueue and dequeue are both `O(1)`.”

### Member 3 — Queues and visit lifecycle

“Visits are retained in a singly linked list, so finding a visit, completing or canceling it, and checking for an active patient visit are `O(V)` worst case. Calling the next patient removes queue IDs in FIFO order and searches the visit list for each one. If it has to skip `k` stale or canceled entries, the worst case is `O(kV)`, with `k` bounded by that clinic queue’s current length. Canceled entries are not removed from the queue immediately, which is why that skip cost matters.”

### Member 4 — Combined complexity and memory

“Total storage is `O(P + D + V + Q + text)` plus the fixed 101-bucket array. Queue nodes store visit IDs separately from visit records, and hash nodes store pointers rather than duplicate patients. The program’s menu repeats until the user exits, so total runtime depends on how many actions the user performs. We explain complexity per operation, and distinguish the hash table’s average lookup from its `O(P)` worst case.”

## Summary

- Linked-list lookup and duplicate checking are linear in the number of records.
- The hash table offers average constant-time lookup only under a distribution assumption; worst case is linear.
- A queue’s ordinary enqueue and dequeue are constant time, but `callNextPatient` can perform repeated linear visit searches while discarding unusable entries.
- Application storage grows linearly with patients, doctors, visits, queued IDs, and their text; the 101-bucket array is fixed-size.
