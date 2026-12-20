#include "patient.h"

/* Treatment status changes are handled by updatePatientStatus in patient.c.
   This module provides a small helper used by the application. */
int startTreatment(Patient patients[], int count, int id)
{
    return updatePatientStatus(patients, count, id, IN_TREATMENT);
}
