#include "priority.h"

void sortByPriority(Patient patients[], int count)
{
    int i, j;
    Patient temp;

    /* Higher severity first; equal severity keeps arrival order (FIFO). */
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (patients[j].severity < patients[j + 1].severity ||
                (patients[j].severity == patients[j + 1].severity &&
                 patients[j].arrival_order > patients[j + 1].arrival_order)) {
                temp = patients[j];
                patients[j] = patients[j + 1];
                patients[j + 1] = temp;
            }
        }
    }
}
