#ifndef FILEIO_H
#define FILEIO_H
#include "queue.h"
#define ROW_SIZE 4096
int FileWriteQueue(const char *filename, const struct tQueue *q, const char *mode);
int FileLoadRows(const char *filename, char **first, char **second);
int FileLoadNumbers(const char *filename, struct tQueue *q);
int FileGenerateRandom(const char *filename, int count);
#endif
