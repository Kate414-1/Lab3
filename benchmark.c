#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "queue.h"
#include "sort.h"
#include "fileio.h"
#include "benchmark.h"

int BenchmarkRun(char *filename)
{
    struct tQueue queue;
    int *a;
    struct tNode *p;
    clock_t t1, t2;
    double t_select;
    double t_quick;
    int count;
    int i;

    QueueInit(&queue);
    count = FileLoadNumbers(filename, &queue);
    if (count < 0)
    {
        QueueClear(&queue);
        return 1;
    }
    if (count == 0)
    {
        printf("Файл %s не содержит чисел.\n", filename);
        QueueClear(&queue);
        return 1;
    }
    /* копируем числа в массив для быстрой сортировки */
    a = (int *)malloc(count * sizeof(int));
    if (a == NULL)
    {
        printf("Не удалось выделить память.\n");
        QueueClear(&queue);
        return 1;
    }
    i = 0;
    for (p = queue.head; p != NULL; p = p->next)
    {
        a[i] = p->value;
        i++;
    }
    /* сортировка прямого выбора на списке */
    t1 = clock();
    SortSelection(&queue);
    t2 = clock();
    t_select = (double)(t2 - t1) / CLOCKS_PER_SEC;
    /* быстрая сортировка Хоара на массиве */
    t1 = clock();
    QuickSort(a, 0, count - 1);
    t2 = clock();
    t_quick = (double)(t2 - t1) / CLOCKS_PER_SEC;
    printf("Файл %s: %d чисел\n", filename, count);
    printf("  Сортировка прямого выбора (список):  %lf c.\n", t_select);
    printf("  Быстрая сортировка Хоара (массив):   %lf c.\n", t_quick);
    free(a);
    QueueClear(&queue);
    return 0;
}
