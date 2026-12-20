#include <stdio.h>
#include <string.h>
#include "file_handler.h"

int savePatients(const Patient patients[], int count, const char *filename)
{
    FILE *fp;
    int i;

    if (filename == NULL || count < 0 || count > MAX_PATIENTS) return 0;
    fp = fopen(filename, "w");
    if (fp == NULL) return 0;

    for (i = 0; i < count; i++) {
        if (fprintf(fp, "%d|%s|%d|%d|%d|%d|%d\n",
                    patients[i].id, patients[i].name, patients[i].age,
                    patients[i].severity, (int)patients[i].priority,
                    (int)patients[i].status, patients[i].arrival_order) < 0) {
            fclose(fp);
            return 0;
        }
    }
    return fclose(fp) == 0;
}

int loadPatients(Patient patients[], int *count, const char *filename)
{
    FILE *fp;
    Patient p;
    int priority, status, order, loaded = 0;
    char line[256];

    if (patients == NULL || count == NULL || filename == NULL) return 0;
    fp = fopen(filename, "r");
    if (fp == NULL) {
        *count = 0;
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL && loaded < MAX_PATIENTS) {
        if (sscanf(line, "%d|%49[^|]|%d|%d|%d|%d|%d",
                   &p.id, p.name, &p.age, &p.severity,
                   &priority, &status, &order) == 7) {
            if (p.id > 0 && p.age >= 0 && p.age <= 120 &&
                assignPriority(p.severity) != 0 &&
                priority == (int)assignPriority(p.severity) &&
                status >= WAITING && status <= COMPLETED &&
                findPatientById(patients, loaded, p.id) == -1) {
                p.priority = (Priority)priority;
                p.status = (TreatmentStatus)status;
                p.arrival_order = order;
                patients[loaded++] = p;
            }
        }
    }
    fclose(fp);
    *count = loaded;
    return 1;
}
