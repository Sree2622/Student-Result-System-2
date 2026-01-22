#include "reader.h"
#include "valid.h"
#include <string.h>

FILE *openInputFile(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (!fp)
        printf("File not found: %s\n", filename);
    return fp;
}

void closeInputFile(FILE *fp)
{
    if (fp)
        fclose(fp);
}

int readStudentData(FILE *fp, StudentData *data)
{
    char id[20], name[50];
    int stdscore[COMPONENTS];
    data->count = 0;

    fscanf(fp, "%*[^\n]\n"); // skip header

    while (fscanf(fp,
        "%[^,],%[^,],%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",
        id, name,
        &stdscore[0], &stdscore[1], &stdscore[2], &stdscore[3],
        &stdscore[4], &stdscore[5], &stdscore[6], &stdscore[7],
        &stdscore[8], &stdscore[9]) == 12)
    {
        if (!checkID(id) ||
            duplicate(data->ids, data->count, id) ||
            !nameValid(name) ||
            !checkMarks(stdscore, COMPONENTS))
        {
            printf("Error in record: %s, %s\n", id, name);
            continue;
        }

        int subjectMarks[SUBJECTS];
        for (int i = 0, j = 0; i < SUBJECTS; i++, j += 2)
            subjectMarks[i] = stdscore[j] + stdscore[j + 1];

        strcpy(data->ids[data->count], id);
        strcpy(data->names[data->count], name);
        for (int i = 0; i < SUBJECTS; i++)
            data->marks[data->count][i] = subjectMarks[i];

        data->count++;
    }
    return data->count;
}
