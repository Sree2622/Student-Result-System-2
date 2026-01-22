#ifndef MARKSMODULE_H
#define MARKSMODULE_H

typedef struct {
    char grade;
    int minPercentage;
    int maxPercentage;
} Mark;

char getGrade(float percentage);
float computeCGPA(char grade);

#endif
