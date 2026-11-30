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
int QueueInsert(struct tQueue *q, int value);
int QueueDelete(struct tQueue *q, int *value);
void QueuePrint(const struct tQueue *q);
int QueueEdit(struct tQueue *q, int number, int value);
int QueueSize(const struct tQueue *q);
int QueueFillFromString(struct tQueue *q, char *str);
void QueueClear(struct tQueue *q);
#endif
