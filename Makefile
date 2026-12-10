TARGET = lab3
BINARY = lab3_binary

.PHONY: all clean

all: $(BINARY)

clean:
	rm -f *.o $(BINARY)

main.o: main.c queue.h sort.h fileio.h benchmark.h
	gcc -c -o main.o main.c

queue.o: queue.c queue.h
	gcc -c -o queue.o queue.c

sort.o: sort.c sort.h queue.h
	gcc -c -o sort.o sort.c

fileio.o: fileio.c fileio.h queue.h
	gcc -c -o fileio.o fileio.c

benchmark.o: benchmark.c benchmark.h queue.h sort.h fileio.h
	gcc -c -o benchmark.o benchmark.c

$(BINARY): main.o queue.o sort.o fileio.o benchmark.o
	gcc -o $(BINARY) main.o queue.o sort.o fileio.o benchmark.o

