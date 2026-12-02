#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>
#include <errno.h>
#include <ctype.h>
#include "fileio.h"

int IsEmptyLine(char *s)
{
    int i;

    for (i = 0; s[i] != '\0'; i++)
        if (s[i] != ' ' && s[i] != '\t' && s[i] != '\n' && s[i] != '\r')
            return 0;
    return 1;
}


int FileWriteQueue(char *filename, struct tQueue *q, char *mode)
{
    FILE *fp;
    struct tNode *p;
    int err = 0;

    fp = fopen(filename, mode);

    if (fp == NULL)
    {
        printf("Не удается открыть файл %s\n", filename);
        return 1;
    }

    for (p = q->head; p != NULL; p = p->next)
    {
        if (fprintf(fp, "%d ", p->value) < 0)
        {
            err = 1;
            break;
        }
    }

    if (err == 0 && fprintf(fp, "\n") < 0)
        err = 1;

    if (fclose(fp) != 0)
        err = 1;

    if (err != 0)
        printf("Ошибка записи в файл %s\n", filename);

    return err;
}


int ReadRow(FILE *fp, char **row)
{
    int size = ROW_SIZE;
    int len = 0;
    int c;
    char *buf;
    char *q;

    *row = NULL;

    buf = malloc(size);

    if (buf == NULL)
        return -1;

    while ((c = fgetc(fp)) != EOF && c != '\n')
    {
        if (c == '\0')
        {
            free(buf);
            return -1;
        }

        if (len == size - 1)
        {
            if (size > INT_MAX / 2)
            {
                free(buf);
                return -1;
            }

            q = realloc(buf, 2 * size);

            if (q == NULL)
            {
                free(buf);
                return -1;
            }

            buf = q;
            size = 2 * size;
        }

        buf[len++] = (char)c;
    }

    if (ferror(fp))
    {
        free(buf);
        return -1;
    }

    if (c == EOF && len == 0)
    {
        free(buf);
        return 0;
    }

    buf[len] = '\0';
    *row = buf;

    return 1;
}



int FileLoadRows(char *filename, char **first, char **second)
{
    FILE *fp;
    char *row;
    int rows = 0;
    int status = 0;

    *first = NULL;
    *second = NULL;

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("Не удается открыть файл %s\n", filename);
        return -1;
    }

    while (rows < 2 && (status = ReadRow(fp, &row)) == 1)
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

    if (fclose(fp) != 0)
        status = -1;

    if (status < 0)
    {
        free(*first);
        free(*second);

        *first = NULL;
        *second = NULL;

        printf("Ошибка чтения файла %s\n", filename);
        return -1;
    }

    return rows;
}



int FileLoadNumbers(char *filename, struct tQueue *q)
{
    FILE *fp;
    char *row;
    char *p;
    char *end;
    long number;
    int count = 0;
    int status;
    int err = 0;

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("Не удается открыть файл %s\n", filename);
        return -1;
    }

    while ((status = ReadRow(fp, &row)) == 1)
    {
        p = row;

        while (*p != '\0')
        {
            if (isspace((unsigned char)*p))
            {
                p++;
                continue;
            }

            errno = 0;
            number = strtol(p, &end, 10);

            if (p == end ||
                (*end != '\0' && !isspace((unsigned char)*end)) ||
                errno == ERANGE ||
                number < INT_MIN || number > INT_MAX)
            {
                printf("Некорректное или слишком большое число в файле %s\n",
                       filename);
                err = 1;
                break;
            }

            if (count == INT_MAX || QueueInsert(q, (int)number) != 0)
            {
                printf("Слишком много чисел или не хватает памяти.\n");
                err = 1;
                break;
            }

            count++;
            p = end;
        }

        free(row);

        if (err != 0)
            break;
    }

    if (status < 0)
        err = 1;

    if (fclose(fp) != 0)
        err = 1;

    if (err != 0)
    {
        printf("Не удалось загрузить числа из файла %s\n", filename);
        return -1;
    }

    return count;
}



int FileGenerateRandom(char *filename, int count)
{
    FILE *fp;
    int i;
    int err = 0;

    fp = fopen(filename, "w");

    if (fp == NULL)
    {
        printf("Не удается открыть файл %s\n", filename);
        return 1;
    }

    srand((unsigned)time(NULL));

    for (i = 0; i < count; i++)
    {
        if (fprintf(fp, "%d ", rand() % 10000) < 0)
        {
            err = 1;
            break;
        }
    }

    if (err == 0 && fprintf(fp, "\n") < 0)
        err = 1;

    if (fclose(fp) != 0)
        err = 1;

    if (err != 0)
        printf("Ошибка записи в файл %s\n", filename);

    return err;
}

