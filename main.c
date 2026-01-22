#include <stdio.h>
#include "reader.h"
#include "valid.h"
#include "marksmodule.h"

int main(void)
{
    StudentData data;

    FILE *fp = openInputFile("input.txt");
    if (!fp)
        return 1;

    int count = readStudentData(fp, &data);
    closeInputFile(fp);

    if (count == 0) {
        printf("No valid records found.\n");
        return 0;
    }

    float percentages[MAX], cgpa[MAX];
    char grades[MAX];
    float sum = 0, high = 0, low = 100;
    int gradeCount[6] = {0};

    for (int i = 0; i < count; i++) {
        int total = 0;
        for (int j = 0; j < SUBJECTS; j++)
            total += data.marks[i][j];

        percentages[i] = (float) total / SUBJECTS;
        grades[i] = getGrade(percentages[i]);
        cgpa[i] = computeCGPA(grades[i]);

        sum += percentages[i];
        if (percentages[i] > high) high = percentages[i];
        if (percentages[i] < low)  low  = percentages[i];

        if (grades[i] >= 'A' && grades[i] <= 'F')
            gradeCount[grades[i] - 'A']++;
    }

    printf("\nID        Name       Algo KRR OS  GT  DS  %%     Grade CGPA\n");
    for (int i = 0; i < count; i++) {
        printf("%-10s %-10s",
               data.ids[i], data.names[i]);

        for (int j = 0; j < SUBJECTS; j++)
            printf(" %-3d", data.marks[i][j]);

        printf(" %6.2f   %c    %.1f\n",
               percentages[i], grades[i], cgpa[i]);
    }

    printf("\nClass Avg: %.2f\nHighest: %.2f\nLowest: %.2f\n",
           sum / count, high, low);

    return 0;
}
