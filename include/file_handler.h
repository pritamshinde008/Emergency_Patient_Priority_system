#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "patient.h"

#define DATA_FILE "data/patients.txt"

int savePatients(const Patient patients[], int count, const char *filename);
int loadPatients(Patient patients[], int *count, const char *filename);

#endif
