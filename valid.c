#include "valid.h"
#include <string.h>
#include <ctype.h>

int checkID(char *id)
{
    for (int i = 0; id[i]; i++)
        if (!isalnum(id[i]))
            return 0;
    return 1;
}

int duplicate(char ids[][20], int count, char *id)
{
    for (int i = 0; i < count; i++)
        if (strcmp(ids[i], id) == 0)
            return 1;
    return 0;
}

int nameValid(char *name)
{
    for (int i = 0; name[i]; i++)
        if (!isalpha(name[i]))
            return 0;
    return 1;
}

int checkMarks(int marks[], int count)
{
    for (int i = 0; i < count; i++)
        if (marks[i] < 0 || marks[i] > 100)
            return 0;
    return 1;
}
