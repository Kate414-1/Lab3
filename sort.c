#include <stdlib.h>
#include "sort.h"

void swap(int *x, int *y);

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

// Быстрая сортировка для списка (очереди) - выделяет новую очередь для каждого списка
void QuickSort(struct tQueue *queue)
{
    struct tQueue less, greater, result;
    struct tNode *pivot;
    struct tNode *current;
    struct tNode *temp;

    // Базовый случай: пустой или один элемент
    if (queue->head == NULL || queue->head->next == NULL)
        return;

    // Выбираем опорный элемент (первый элемент)
    pivot = queue->head;
    queue->head = pivot->next;
    pivot->next = NULL;

    // Инициализируем временные очереди
    QueueInit(&less);
    QueueInit(&greater);
    QueueInit(&result);

    // Разделяем список на два: меньше опорного и больше опорного
    current = queue->head;
    queue->head = NULL;
    queue->tail = NULL;

    while (current != NULL)
    {
        temp = current->next;
        current->next = NULL;

        if (current->value < pivot->value)
            QueueInsert(&less, current->value);
        else
            QueueInsert(&greater, current->value);

        current = temp;
    }

    // Рекурсивно сортируем оба списка
    QuickSort(&less);
    QuickSort(&greater);

    // Объединяем списки: less + pivot + greater
    QueueInit(&result);

    // Добавляем все элементы из less
    current = less.head;
    while (current != NULL)
    {
        temp = current->next;
        current->next = NULL;
        QueueInsert(&result, current->value);
        current = temp;
    }

    // Добавляем pivot
    QueueInsert(&result, pivot->value);

    // Добавляем все элементы из greater
    current = greater.head;
    while (current != NULL)
    {
        temp = current->next;
        current->next = NULL;
        QueueInsert(&result, current->value);
        current = temp;
    }

    // Копируем результат обратно в queue
    queue->head = result.head;
    queue->tail = result.tail;
}
