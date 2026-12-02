#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "fileio.h"

int IsEmptyLine(const char *s)
{
    int i;

    for (i = 0; s[i] != '\0'; i++)
        if (s[i] != ' ' && s[i] != '\t' && s[i] != '\n' && s[i] != '\r')
            return 0;
    return 1;
}

int FileWriteQueue(const char *filename, const struct tQueue *q, const char *mode)
{
    FILE *fp;
    struct tNode *p;

    fp = fopen(filename, mode);
    if (fp == NULL)
    {
        printf("Не удается открыть файл %s\n", filename);
        return 1;
    }
    for (p = q->head; p != NULL; p = p->next)
        fprintf(fp, "%d ", p->value);
    fprintf(fp, "\n");
    fclose(fp);
    return 0;
}

char *ReadRow(FILE *fp)
{
    char *buf;
    char *q;
    char *p;
    int size;

    size = ROW_SIZE;
    buf = (char *)malloc(size);
    if (buf == NULL)
        return NULL;
    buf[0] = '\0';
    while (fgets(buf + strlen(buf), size - strlen(buf), fp) != NULL)
    {
        p = strchr(buf, '\n');
        if (p != NULL)
        {
            *p = '\0';
            return buf;
        }
        q = (char *)realloc(buf, 2 * size);
        if (q == NULL)
        {
            free(buf);
            return NULL;
        }
        buf = q;
        size = 2 * size;
    }
    if (buf[0] == '\0')
    {
        free(buf);
        return NULL;
    }
    return buf;
}

int FileLoadRows(const char *filename, char **first, char **second)
{
    FILE *fp;
    char *row;
    int rows;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Не удается открыть файл %s\n", filename);
        return -1;
    }
    rows = 0;
    *first = NULL;
    *second = NULL;
    while (rows < 2 && (row = ReadRow(fp)) != NULL)
    {
        if (IsEmptyLine(row))
            free(row);
        else
        {
            if (rows == 0)
                *first = row;
            else
                *second = row;
            rows++;
        }
    }
    fclose(fp);
    return rows;
}

int FileLoadNumbers(const char *filename, struct tQueue *q)
{
    FILE *fp;
    int value;
    int count;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Не удается открыть файл %s\n", filename);
        return -1;
    }
    count = 0;
    while (fscanf(fp, "%d", &value) == 1)
    {
        if (QueueInsert(q, value) != 0)
        {
            fclose(fp);
            return -2;
        }
        count++;
    }
    fclose(fp);
    return count;
}

int FileGenerateRandom(const char *filename, int count)
{
    FILE *fp;
    long int ltime;
    int i;

    fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("Не удается открыть файл %s\n", filename);
        return 1;
    }
    ltime = time(NULL);
    srand((unsigned)ltime);
    for (i = 0; i < count; i++)
        fprintf(fp, "%d ", rand() % 10000);
    fprintf(fp, "\n");
    fclose(fp);
    return 0;
}
