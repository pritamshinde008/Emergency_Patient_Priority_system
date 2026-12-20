#include <string.h>
#include "patient.h"

Priority assignPriority(int severity)
{
    if (severity >= 8 && severity <= 10) return CRITICAL;
    if (severity >= 4 && severity <= 7) return SERIOUS;
    if (severity >= 1 && severity <= 3) return MINOR;
    return 0;
}

const char *priorityName(Priority priority)
{
    switch (priority) {
        case CRITICAL: return "Critical";
        case SERIOUS: return "Serious";
        case MINOR: return "Minor";
        default: return "Unknown";
    }
}

const char *statusName(TreatmentStatus status)
{
    switch (status) {
        case WAITING: return "Waiting";
        case IN_TREATMENT: return "In treatment";
        case COMPLETED: return "Completed";
        default: return "Unknown";
    }
}

int findPatientById(const Patient patients[], int count, int id)
{
    int i;
    for (i = 0; i < count; i++) {
        if (patients[i].id == id) return i;
    }
    return -1;
}

int addPatient(Patient patients[], int *count, Patient patient)
{
    if (patients == NULL || count == NULL || *count < 0 ||
        *count >= MAX_PATIENTS || patient.id <= 0 ||
        patient.age < 0 || patient.age > 120 ||
        assignPriority(patient.severity) == 0 ||
        patient.name[0] == '\0' ||
        findPatientById(patients, *count, patient.id) != -1) {
        return 0;
    }

    patient.priority = assignPriority(patient.severity);
    patient.status = WAITING;
    patient.arrival_order = *count;
    patients[*count] = patient;
    (*count)++;
    return 1;
}

int updatePatientStatus(Patient patients[], int count, int id,
                        TreatmentStatus new_status)
{
    int index = findPatientById(patients, count, id);
    if (index < 0 || new_status < WAITING || new_status > COMPLETED) {
        return 0;
    }
    patients[index].status = new_status;
    return 1;
}
