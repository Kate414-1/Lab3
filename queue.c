#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include <ctype.h>
#include "queue.h"

void QueueInit(struct tQueue *q)
{
    q->head = NULL;
    q->tail = NULL;
}

int QueueInsert(struct tQueue *q, int value)
{
    struct tNode *node;

    node = (struct tNode *)malloc(sizeof(struct tNode));
    if (node == NULL)
        return 1;
    node->value = value;
    node->next = NULL;
    if (q->tail == NULL)
        q->head = node;
    else
        q->tail->next = node;
    q->tail = node;
    return 0;
}

int QueueDelete(struct tQueue *q, int *value)
{
    struct tNode *node;

    if (q->head == NULL)
        return 1;
    node = q->head;
    *value = node->value;
    q->head = node->next;
    if (q->head == NULL)
        q->tail = NULL;
    free(node);
    return 0;
}

void QueuePrint(const struct tQueue *q)
{
    struct tNode *p;

    for (p = q->head; p != NULL; p = p->next)
        printf("%d ", p->value);
    printf("\n");
}

int QueueEdit(struct tQueue *q, int number, int value)
{
    struct tNode *p;
    int i;
    if (number < 1)
        return 1;
    p = q->head;
    for (i = 1; i < number && p != NULL; i++)
        p = p->next;
    if (p == NULL)
        return 1;
    p->value = value;
    return 0;
}

int QueueSize(const struct tQueue *q)
{
    struct tNode *p;
    int count;
    count = 0;
    for (p = q->head; p != NULL; p = p->next)
        count++;
    return count;
}


int QueueFillFromString(struct tQueue *q, char *str)
{
    char *p;
    char *end;
    long number;
    int count;

    count = 0;
    p = str;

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
            (*end != '\0' && !isspace((unsigned char)*end)))
        {
            printf("Ошибка! Введено некорректное число. ");
            printf("Значение пропущено.\n");

            while (*p != '\0' && !isspace((unsigned char)*p))
                p++;

            continue;
        }

        if (errno == ERANGE || number < INT_MIN || number > INT_MAX)
        {
            printf("Ошибка! Слишком большое или слишком маленькое число!\n");
            printf("Допустимый диапазон: от %d до %d.\n", INT_MIN, INT_MAX);
            printf("Число пропущено.\n");

            p = end;
            continue;
        }

        if (QueueInsert(q, (int)number) != 0)
            return -1;

        p = end;
        count++;
    }

    return count;
}

void QueueClear(struct tQueue *q)
{
    int value;

    while (QueueDelete(q, &value) == 0);
}
