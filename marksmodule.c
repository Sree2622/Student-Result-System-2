#include "marksmodule.h"

static Mark gradeTable[] = {
    {'A', 90, 100},
    {'B', 80, 89},
    {'C', 70, 79},
    {'D', 60, 69},
    {'E', 50, 59},
    {'F', 0, 49}
};

char getGrade(float percentage)
{
    int size = sizeof(gradeTable) / sizeof(Mark);
    for (int i = 0; i < size; i++) {
        if (percentage >= gradeTable[i].minPercentage &&
            percentage <= gradeTable[i].maxPercentage)
            return gradeTable[i].grade;
    }
    return 'F';
}

float computeCGPA(char grade)
{
    switch (grade) {
        case 'A': return 10.0;
        case 'B': return 9.0;
        case 'C': return 8.0;
        case 'D': return 7.0;
        case 'E': return 6.0;
        default:  return 0.0;
    }
}
