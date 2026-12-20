# Detailed Design

## Architecture
User -> Menu (`main.c`) -> Patient / Priority / Treatment modules -> File Handler -> `data/patients.txt`

## Data design
`Patient` stores ID, name, age, severity, priority, treatment status and arrival order. `Priority` and `TreatmentStatus` are enumerations. The application stores up to 100 patients.

## Priority logic
Severity 8-10 = Critical; 4-7 = Serious; 1-3 = Minor. Sorting is descending by severity. Equal severity uses arrival order (FIFO).

## Important functions
- `assignPriority(severity)`: returns the category for a valid severity.
- `addPatient(...)`: validates and adds a unique patient.
- `findPatientById(...)`: returns array index or -1.
- `sortByPriority(...)`: orders the display list.
- `startTreatment(...)`: changes status to In Treatment.
- `updatePatientStatus(...)`: updates status.
- `savePatients(...)` / `loadPatients(...)`: persist records.

## Validation and errors
Reject empty names, invalid age, severity outside 1-10, duplicate IDs and capacity overflow. File open/write failures are reported. Invalid menu entries are rejected.

## Unit-test plan
Google Test checks priority boundaries, invalid severity, registration, duplicate IDs, age validation, searching, treatment updates and queue order.
