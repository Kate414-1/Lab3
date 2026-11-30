#ifndef QUEUE_H
#define QUEUE_H

struct tNode
{
    int value;
    struct tNode *next;
};

struct tQueue
{
    struct tNode *head;
    struct tNode *tail;
};

void QueueInit(struct tQueue *q);
int QueueInsert(struct tQueue *q, int value);             /* вставка элемента в конец очереди */
int QueueDelete(struct tQueue *q, int *value);            /* удаление элемента из начала очереди */
void QueuePrint(const struct tQueue *q);                  /* вывод списка на экран */
int QueueEdit(struct tQueue *q, int number, int value);   /* редактирование значения элемента по его номеру */
int QueueSize(const struct tQueue *q);                    /* количество элементов в очереди */
int QueueFillFromString(struct tQueue *q, char *str);     /* заполнение очереди числами из строки */
void QueueClear(struct tQueue *q);                        /* удаление всех элементов очереди */
#endif
