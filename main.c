#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>
#include "queue.h"
#include "sort.h"
#include "fileio.h"
#include "benchmark.h"
#define MAX_GENERATE_COUNT 100000

int ReadLine(char *buf, int size)
{
    char *p;
    int c;

    if (fgets(buf, size, stdin) == NULL)
    {
        buf[0] = '\0';
        return 0;
    }
    p = strchr(buf, '\n');
    if (p != NULL)
        *p = '\0';
    else
    {
        c = getchar();
        if (c != '\n' && c != EOF)
        {
            while ((c = getchar()) != '\n' && c != EOF);
            buf[0] = '\0';
            printf("Ошибка! Слишком длинная строка.\n");
            return -1;
        }
    }
    return 1;
}


int ParseInt(const char *str, int *result)
{
    char *end;
    long number;

    errno = 0;
    number = strtol(str, &end, 10);
    if (end == str || *end != '\0')
        return 1;
    if (errno == ERANGE || number < INT_MIN || number > INT_MAX)
        return 2;
    *result = (int)number;
    return 0;
}


int ReadAnswer(void)
{
    char buf[16];
    int status;

    while (1)
    {
        status = ReadLine(buf, sizeof(buf));
        if (status == 0)
            return 0;
        if (status == 1)
        {
            if (strcmp(buf, "да") == 0 || strcmp(buf, "Да") == 0 ||
                strcmp(buf, "ДА") == 0)
                return 1;
            if (strcmp(buf, "нет") == 0 || strcmp(buf, "Нет") == 0 ||
                strcmp(buf, "НЕТ") == 0)
                return 0;
        }
        printf("Ошибка! Введите да или нет: ");
    }
}


void RunInteractive(void)
{
    char buf[ROW_SIZE];
    char fname[ROW_SIZE];
    struct tQueue queue;
    int count;
    int number;
    int value;
    int err;
    int repeat;
    int status;

    do
    {
        printf("Введите последовательность чисел через пробел:(Допустимый диапазон: от -2147483648 до 2147483647)\n");
        do
        {
            status = ReadLine(buf, ROW_SIZE);
            if (status == 0)
                return;
            if (status < 0)
                printf("Введите ряд повторно: ");
        } while (status < 0);
        QueueInit(&queue);
        count = QueueFillFromString(&queue, buf);
        if (count < 0)
        {
            printf("Не удалось выделить память.\n");
            exit(EXIT_FAILURE);
        }
        if (count == 0)
            printf("Не введено ни одного числа.\n");
        else
        {
            printf("Исходный ряд:\n");
            QueuePrint(&queue);
            printf("Изменить значение элемента по его номеру? (да/нет): ");
            if (ReadAnswer())
            {
                while (1)
                {
                    printf("Введите номер элемента (от 1 до %d): ", QueueSize(&queue));
                    status = ReadLine(buf, ROW_SIZE);
                    if (status == 0)
                    {
                        QueueClear(&queue);
                        return;
                    }
                    if (status < 0)
                        continue;
                    err = ParseInt(buf, &number);
                    if (err == 2)
                        printf("Ошибка! Число выходит за допустимый диапазон.\n");
                    else if (err == 1)
                        printf("Ошибка! Введите целое число.\n");
                    else if (number < 1 || number > QueueSize(&queue))
                        printf("Ошибка! Такого элемента нет.\n");
                    else
                        break;
                }

                while (1)
                {
                    printf("Введите новое значение элемента: ");
                    status = ReadLine(buf, ROW_SIZE);
                    if (status == 0)
                    {
                        QueueClear(&queue);
                        return;
                    }
                    if (status < 0)
                        continue;
                    err = ParseInt(buf, &value);
                    if (err == 2)
                        printf("Ошибка! Число выходит за допустимый диапазон.\n");
                    else if (err == 1)
                        printf("Ошибка! Введите целое число.\n");
                    else
                        break;
                }

                if (QueueEdit(&queue, number, value) != 0)
                    printf("Элемент не найден.\n");
                else
                {
                    printf("Изменённый ряд:\n");
                    QueuePrint(&queue);
                }
            }

            do
            {
                printf("Введите имя файла для сохранения ряда: ");
                status = ReadLine(fname, ROW_SIZE);
            } while (status < 0);

            err = 1;
            if (fname[0] == '\0')
                printf("Ряд не будет сохранён: имя файла не введено.\n");
            else
            {
                err = FileWriteQueue(fname, &queue, "w");
                if (err == 0)
                    printf("Исходный ряд записан в файл %s\n", fname);
            }

            SortSelection(&queue);
            printf("Отсортированный ряд:\n");
            QueuePrint(&queue);

            if (err == 0)
            {
                err = FileWriteQueue(fname, &queue, "a");
                if (err == 0)
                    printf("Отсортированный ряд записан в файл %s\n", fname);
            }
        }
        QueueClear(&queue);
        printf("Повторить работу? (да/нет): ");
        repeat = ReadAnswer();
    } while (repeat);
}


int RunFileMode(const char *filename)
{
    char *first;
    char *second;
    struct tQueue queue;
    int rows;

    rows = FileLoadRows(filename, &first, &second);

    if (rows < 0)
        return 1;

    if (rows == 0)
    {
        printf("Файл %s не содержит рядов чисел.\n", filename);
        return 1;
    }

    printf("Предыдущий введенный ряд:\n%s\n", first);

    if (rows == 2)
        printf("Отсортированный ряд:\n%s\n", second);
    else
    {
        QueueInit(&queue);

        if (QueueFillFromString(&queue, first) < 0)
        {
            printf("Не удалось выделить память.\n");

            QueueClear(&queue);
            free(first);
            free(second);

            return 1;
        }

        SortSelection(&queue);

        printf("Отсортированный ряд:\n");
        QueuePrint(&queue);

        QueueClear(&queue);
    }

    free(first);
    free(second);

    return 0;
}


int RunBenchmark(int argc, char *argv[])
{
    int i;
    int err = 0;

    for (i = 2; i < argc; i++)
    {
        if (BenchmarkRun(argv[i]) != 0)
            err = 1;
    }

    return err;
}


int main(int argc, char *argv[])
{
    int count;

    if (argc == 1)
        RunInteractive();
    else if (strcmp(argv[1], "--file") == 0 && argc == 3)
    return RunFileMode(argv[2]);
    else if (strcmp(argv[1], "--benchmark") == 0 && argc >= 3)
    return RunBenchmark(argc, argv);

    else if (strcmp(argv[1], "--generate") == 0 && argc == 4)
    {
        if (ParseInt(argv[3], &count) != 0 ||
           count < 1 || count > MAX_GENERATE_COUNT)
        {
           printf("Ошибка! Количество чисел должно быть от 1 до %d.\n",
           MAX_GENERATE_COUNT);
           exit(1);
        }
        if (FileGenerateRandom(argv[2], count) != 0)
            return EXIT_FAILURE;
    }
    else
    {
        printf("Синтаксис команды:\n");
        printf("  %s                                    — интерактивный режим\n", argv[0]);
        printf("  %s --file файл                        — вывести ряды из файла\n", argv[0]);
        printf("  %s --benchmark файл1 [файл2 ...]      — сравнение скорости сортировок\n", argv[0]);
        printf("  %s --generate файл количество         — создать файл со случайными числами\n", argv[0]);
        exit(1);
    }
    return 0;
}
