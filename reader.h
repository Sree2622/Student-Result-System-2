#ifndef READER_H
#define READER_H

#include <stdio.h>

#define MAX 100
#define SUBJECTS 5
#define COMPONENTS 10

typedef struct {
    char ids[MAX][20];
    char names[MAX][50];
    int marks[MAX][SUBJECTS];
    int count;
} StudentData;

FILE *openInputFile(const char *filename);
void closeInputFile(FILE *fp);
int readStudentData(FILE *fp, StudentData *data);

#endif
