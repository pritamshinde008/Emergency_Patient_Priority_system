<<<<<<< HEAD
# Emergency Patient Prioritisation System

A simple console-based C project for registering emergency patients and arranging them by urgency.

## Features
- Register a patient with name, age and severity (1-10).
- Automatically assign priority: Critical (8-10), Serious (4-7), Minor (1-3).
- Display patients in priority order; patients with equal severity remain FIFO.
- Start treatment and mark treatment completed.
- Display an alert when a Critical patient is registered.
- Save and load records using `data/patients.txt`.

## Build and run
Requires GCC and Make. From the project folder:

```sh
make all
make run
```

On Windows, use `mingw32-make` if that is the Make command installed.

## Tests
Google Test (gTest) and a C++ compiler are required:

```sh
make test
```

The test suite contains 14 cases covering priority assignment, validation, registration, searching, treatment and queue ordering. The application itself is written in C; C++ is used only by the Google Test file.

## Priority rule
- Severity 8-10: Critical
- Severity 4-7: Serious
- Severity 1-3: Minor

This is an academic demonstration only. Real triage decisions must be made by qualified medical professionals.
=======
# Emergency_Patient_Priority_system
>>>>>>> f63639334fd7fbf00c37da065ef4c60d4ea583f6
