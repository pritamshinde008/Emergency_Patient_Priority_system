#ifndef PATIENT_H
#define PATIENT_H

#define MAX_PATIENTS 100
#define NAME_LENGTH 50
#define REASON_LENGTH 100

typedef enum {
    CRITICAL = 1,
    SERIOUS = 2,
    MINOR = 3
} Priority;

typedef enum {
    WAITING = 1,
    IN_TREATMENT = 2,
    COMPLETED = 3
} TreatmentStatus;

typedef struct {
    int id;
    char name[NAME_LENGTH];
    int age;
    int severity; /* 1 to 10 */
    Priority priority;
    TreatmentStatus status;
    int arrival_order;
} Patient;

Priority assignPriority(int severity);
const char *priorityName(Priority priority);
const char *statusName(TreatmentStatus status);
int addPatient(Patient patients[], int *count, Patient patient);
int findPatientById(const Patient patients[], int count, int id);
int updatePatientStatus(Patient patients[], int count, int id,
                        TreatmentStatus new_status);

#endif
