# UniDesk — University Intake System

> **Advanced Programming Project - SRTTU**  
> **Phase 1: Core Object-Oriented Architecture (Console Edition)**

---
## Overview
**UniDesk (SRTTU Intake 405)** is a modular C++ application designed to streamline the registration, verification, class sectioning, and statistical reporting of newly admitted students for the **1405 academic year** at Shahid Rajaee Teacher Training University.

In **Phase 1**, the system implements a strict separation between core domain logic (`core/`) and the console interface (`console/`), built exclusively with foundational Object-Oriented Programming principles in C++11—without inheritance, polymorphism, dynamic memory allocation, or templates.

---
## Key Features (Phase 1)
1. **Student Registration & Strict Validation:**
   - Validates 10-digit unique National IDs, comma-free non-empty full names, binary gender (`M`/`F`), 11-digit mobile numbers starting with `09`, positive Konkoor ranks, valid major codes, and active major capacities.
   - Initializes all newly registered applicants with `Registered` status.

2. **Final Confirmation & Automatic 405 Student ID Issuance:**
   - Transitions `Registered` applicants to `Confirmed` status.
   - Generates sequential student IDs in the format `405` + `<MajorCode>` + `<3-Digit Sequence>` (e.g., `40511001`) using class-level `static` counters per major.

3. **Irreversible Rejection & Capacity Release:**
   - Marks `Registered` or `Confirmed` applicants as `Rejected` (irreversible), automatically freeing up major capacity and excluding them from class sectioning.

4. **Balanced Round-Robin Class Sectioning:**
   - Filters `Confirmed` students per major, sorts them by Konkoor rank via `Student::operator<`, calculates required sections via $\lceil N / 20 \rceil$, and distributes students evenly across sections (`11-A`, `11-B`, ...) using `Section::operator+=`.

5. **Search, Listing & Major Statistics Report:**
   - Exact National ID lookup, formatted student roster display via `operator<<`, and per-major analytics (active capacity, confirmed count, average rank, and best rank).

---

## Supported Majors (405 Intake)
| Major Code | Department / Major Name | Admission Capacity |
| :---: | :--- | :---: |
| `11` | Computer Engineering | 40 |
| `12` | Electrical Engineering | 40 |
| `13` | Mechanical Engineering | 30 |

---

## Architecture & Directory Structure
The project enforces clean separation of concerns so that `core/` classes contain zero direct `std::cin` or `std::cout` dependencies, enabling seamless integration with a Qt GUI in Phase 4.

```
UniDesk/
├── core/
│   ├── UniversityError.h/.cpp
│   ├── Student.h/.cpp
│   ├── Major.h/.cpp
│   ├── Section.h/.cpp   
│   └── UniversitySystem.h/.cpp
├── console/
│   └── main.cpp
├── docs/
│   └── UML.md     
└── README.md
```

## Build & Run
### Prerequisites
- A C++11-compatible compiler (`g++`, `clang++`, or MSVC)
### Compilation (Linux / macOS / Windows Git Bash)
```shell
g++ -std=c++11 -Wall -Wextra \
  core/UniversityError.cpp \
  core/Student.cpp \
  core/Major.cpp \
  core/Section.cpp \
  core/UniversitySystem.cpp \
  console/main.cpp \
  -o UniDesk
```
### Execution
```shell
# Linux / macOS
./UniDesk

# Windows
UniDesk.exe
```

## Console Menu Guide

|**Option**|**Command**|**Description**|
|---|---|---|
|`1`|**Register Student**|Enter applicant details and register under `Registered` status|
|`2`|**Confirm / Reject Student**|Issue `405` student ID (`Confirm`) or permanently reject (`Reject`)|
|`3`|**Search & List Students**|Look up a student by 10-digit National ID or list all records|
|`4`|**Build & Show Sections**|Sort confirmed students by rank and group into `11-A`, `11-B`, etc.|
|`5`|**Major Report**|View active capacity, confirmed count, average rank, and best rank|
|`0`|**Exit**|Safely terminate the application|

## Team Members & Phase 1 Work Split

| **Member Name**          | **Student ID** | **Responsibilities** |
| ------------------------ | -------------- | -------------------- |
| **Javad Hosseinnejad**   | `4041231039`   | Phase 1 & 3          |
| **MohammadAmin Eghbali** | `4041231014`   | Phase 2 & 4          |

## Project Roadmap
- [x] **Phase 1:** Core OOP foundation, fixed arrays, operator overloading, `static` ID generation, exception handling, and console UI.

- [ ] **Phase 2:** Inheritance (`Person`, `Employee`), polymorphism (`Document`: `NationalCard`, `Diploma`), dynamic memory (`Rule of Three`), and Lavizan dormitories (`Lavizan-Boys`, `Lavizan-Girls`).

- [ ] **Phase 3:** Generic `DynamicList<T>` class template, generic sorting function template, event logging, and CSV persistence (`students.csv`).

- [ ] **Phase 4:** Desktop Graphical User Interface using Qt Widgets connected directly to `core/`.
