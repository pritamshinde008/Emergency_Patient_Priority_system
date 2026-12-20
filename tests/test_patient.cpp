#include <gtest/gtest.h>
#include <cstring>
extern "C" {
#include "patient.h"
#include "treatment.h"
#include "priority.h"
}

TEST(PriorityAssignment, CriticalAtEight) { EXPECT_EQ(assignPriority(8), CRITICAL); }
TEST(PriorityAssignment, CriticalAtTen) { EXPECT_EQ(assignPriority(10), CRITICAL); }
TEST(PriorityAssignment, SeriousAtFour) { EXPECT_EQ(assignPriority(4), SERIOUS); }
TEST(PriorityAssignment, SeriousAtSeven) { EXPECT_EQ(assignPriority(7), SERIOUS); }
TEST(PriorityAssignment, MinorAtOne) { EXPECT_EQ(assignPriority(1), MINOR); }
TEST(PriorityAssignment, RejectsZero) { EXPECT_EQ(assignPriority(0), 0); }

static Patient makePatient(int id, const char *name, int severity)
{
    Patient p = {};
    p.id = id;
    std::strncpy(p.name, name, NAME_LENGTH - 1);
    p.age = 25;
    p.severity = severity;
    return p;
}

TEST(PatientRecords, AddsValidPatient)
{
    Patient list[MAX_PATIENTS] = {};
    int count = 0;
    EXPECT_TRUE(addPatient(list, &count, makePatient(101, "Asha", 9)));
    EXPECT_EQ(count, 1);
    EXPECT_EQ(list[0].priority, CRITICAL);
}
TEST(PatientRecords, RejectsDuplicateId)
{
    Patient list[MAX_PATIENTS] = {};
    int count = 0;
    EXPECT_TRUE(addPatient(list, &count, makePatient(101, "Asha", 9)));
    EXPECT_FALSE(addPatient(list, &count, makePatient(101, "Ravi", 5)));
}
TEST(PatientRecords, RejectsInvalidAge)
{
    Patient list[MAX_PATIENTS] = {};
    int count = 0;
    Patient p = makePatient(102, "Ravi", 5);
    p.age = 150;
    EXPECT_FALSE(addPatient(list, &count, p));
}
TEST(PatientRecords, FindsExistingPatient)
{
    Patient list[MAX_PATIENTS] = {};
    int count = 0;
    addPatient(list, &count, makePatient(103, "Mina", 3));
    EXPECT_EQ(findPatientById(list, count, 103), 0);
}
TEST(Treatment, StartsTreatment)
{
    Patient list[MAX_PATIENTS] = {};
    int count = 0;
    addPatient(list, &count, makePatient(104, "Dev", 6));
    EXPECT_TRUE(startTreatment(list, count, 104));
    EXPECT_EQ(list[0].status, IN_TREATMENT);
}
TEST(Treatment, RejectsUnknownPatient)
{
    Patient list[MAX_PATIENTS] = {};
    EXPECT_FALSE(startTreatment(list, 0, 999));
}
TEST(PriorityQueue, CriticalPatientComesFirst)
{
    Patient list[MAX_PATIENTS] = {};
    int count = 0;
    addPatient(list, &count, makePatient(105, "Minor", 2));
    addPatient(list, &count, makePatient(106, "Critical", 10));
    sortByPriority(list, count);
    EXPECT_EQ(list[0].id, 106);
}
TEST(PriorityQueue, SameSeverityKeepsArrivalOrder)
{
    Patient list[MAX_PATIENTS] = {};
    int count = 0;
    addPatient(list, &count, makePatient(107, "First", 8));
    addPatient(list, &count, makePatient(108, "Second", 8));
    sortByPriority(list, count);
    EXPECT_EQ(list[0].id, 107);
}
