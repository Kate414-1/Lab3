#include <stdlib.h>
#include "sort.h"

void swap(int *x, int *y)
{
    int temp;
    temp = *x;
    *x = *y;
    *y = temp;
}

void SortSelection(struct tQueue *queue)
{
    struct tNode *sorted_tail;
    struct tNode *start;
    struct tNode *p;
    struct tNode *prev;
    struct tNode *min;
    struct tNode *min_prev;
    sorted_tail = NULL;
    start = queue->head;
    while (start != NULL && start->next != NULL)
    {
        min = start;
        min_prev = NULL;
        prev = start;
        p = start->next;
        while (p != NULL)
        {
            if (p->value < min->value)
            {
                min = p;
                min_prev = prev;
            }
            prev = p;
            p = p->next;
        }

        if (min == start)
            start = min->next;
        else
            min_prev->next = min->next;

        if (sorted_tail == NULL)
            queue->head = min;
        else
            sorted_tail->next = min;
        min->next = start;
        sorted_tail = min;
    }
    if (start != NULL)
        queue->tail = start;
    else
        queue->tail = sorted_tail;
}

void QuickSort(int *a, int left, int right)
{
    int i, j;
    int s;

    if (left >= right)
        return;
    s = a[(left + right) / 2];
    i = left;
    j = right;
    while (i <= j)
    {
        while (a[i] < s)
            i++;
        while (a[j] > s)
            j--;
        if (i <= j)
        {
            swap(&a[i], &a[j]);
            i++;
            j--;
        }
    }
    QuickSort(a, left, j);
    QuickSort(a, i, right);
}
