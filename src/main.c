#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "patient.h"
#include "priority.h"
#include "file_handler.h"
#include "treatment.h"

static int readInt(const char *prompt)
{
    char line[80], extra;
    int value;
    for (;;)
    {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL)
            return -1;
        if (sscanf(line, " %d %c", &value, &extra) == 1)
            return value;
        puts("Please enter a valid whole number.");
    }
}

static void readText(const char *prompt, char *out, size_t size)
{
    size_t len;
    printf("%s", prompt);
    if (fgets(out, (int)size, stdin) == NULL)
    {
        out[0] = '\0';
        return;
    }
    len = strlen(out);
    if (len > 0 && out[len - 1] == '\n')
        out[len - 1] = '\0';
    else
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }
    }
}

static void showPatients(const Patient patients[], int count)
{
    int i;
    Patient sorted[MAX_PATIENTS];

    if (count == 0)
    {
        puts("\nNo patient records found.");
        return;
    }
    memcpy(sorted, patients, (size_t)count * sizeof(Patient));
    sortByPriority(sorted, count);

    puts("\nID   Name                 Age  Severity  Priority  Status");
    puts("---------------------------------------------------------------");
    for (i = 0; i < count; i++)
    {
        printf("%-4d %-20s %-4d %-9d %-9s %s\n",
               sorted[i].id, sorted[i].name, sorted[i].age,
               sorted[i].severity, priorityName(sorted[i].priority),
               statusName(sorted[i].status));
    }
}

int main(void)
{
    Patient patients[MAX_PATIENTS];
    int count = 0, choice, next_id = 101, i;

    if (!loadPatients(patients, &count, DATA_FILE))
    {
        puts("Starting with an empty patient list.");
    }
    for (i = 0; i < count; i++)
    {
        if (patients[i].id >= next_id)
            next_id = patients[i].id + 1;
    }

    do
    {
        puts("\n=== Emergency Patient Prioritisation System ===");
        puts("1. Register patient");
        puts("2. View patients by priority");
        puts("3. Start treatment");
        puts("4. Mark treatment completed");
        puts("5. Save records");
        puts("0. Exit");
        choice = readInt("Enter choice: ");

        if (choice == 1)
        {
            Patient p = {0};
            p.id = next_id;
            readText("Patient name: ", p.name, sizeof(p.name));
            p.age = readInt("Age (0-120): ");
            p.severity = readInt("Severity (1-10): ");
            if (p.name[0] == '\0' || p.age < 0 || p.age > 120 ||
                assignPriority(p.severity) == 0)
            {
                puts("Invalid patient details. Please try again.");
            }
            else if (addPatient(patients, &count, p))
            {
                next_id++;
                printf("Patient registered. ID: %d | Priority: %s\n",
                       p.id, priorityName(assignPriority(p.severity)));
                if (p.severity >= 8)
                {
                    puts("!!! EMERGENCY ALERT: Critical patient needs immediate attention. !!!");
                }
                if (!savePatients(patients, count, DATA_FILE))
                    puts("Warning: Could not save records.");
            }
            else
            {
                puts("Registration failed: duplicate ID or storage full.");
            }
        }
        else if (choice == 2)
        {
            showPatients(patients, count);
        }
        else if (choice == 3 || choice == 4)
        {
            int id = readInt("Enter patient ID: ");
            int ok = (choice == 3)
                         ? startTreatment(patients, count, id)
                         : updatePatientStatus(patients, count, id, COMPLETED);
            if (ok)
            {
                puts(choice == 3 ? "Treatment started." : "Treatment marked completed.");
                if (!savePatients(patients, count, DATA_FILE))
                    puts("Warning: Could not save records.");
            }
            else
            {
                puts("Patient not found or invalid status update.");
            }
        }
        else if (choice == 5)
        {
            puts(savePatients(patients, count, DATA_FILE)
                     ? "Records saved."
                     : "Could not save records.");
        }
        else if (choice != 0)
        {
            puts("Invalid menu choice.");
        }
    } while (choice != 0);

    if (!savePatients(patients, count, DATA_FILE))
        puts("Warning: final save failed.");
    puts("Thank you. System closed.");
    return 0;
}
