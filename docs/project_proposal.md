# Project Proposal: Emergency Patient Prioritisation System

## Engineering scenario
Healthcare / emergency department. During busy periods, staff need a simple way to record arriving patients and identify who should be attended to first.

## Problem statement
A manually maintained list can make urgent cases harder to identify. The proposed console application stores basic patient details and sorts the waiting list by the entered severity score.

## Proposed solution
A modular C application that registers patients, assigns a priority category, displays the ordered list, updates treatment status and stores records in a text file.

## Target users
For academic demonstration: reception or emergency-desk staff under supervision. The program does not replace clinical judgement.

## Scope
**In scope:** registration, severity-based priority, patient listing, treatment status, critical alert and local text-file storage.

**Out of scope:** diagnosis, medical advice, network access, multiple-user login and real hospital integration.

## Functional requirements
- FR-01: Register a patient with a unique ID, name, age and severity.
- FR-02: Assign Critical, Serious or Minor priority from severity.
- FR-03: Display patients from highest to lowest severity.
- FR-04: Keep equal-severity patients in arrival order.
- FR-05: Update a patient's treatment status.
- FR-06: Save and load patient records.
- FR-07: Show an alert for Critical patients.

## Non-functional requirements
Readable modular code, input validation, checked file operations, warning-free compilation, repeatable unit tests and clear documentation.

## Modules
`main.c` handles the menu; `patient.c` manages records and classification; `priority.c` orders the list; `treatment.c` starts treatment; `file_handler.c` saves and loads records.
