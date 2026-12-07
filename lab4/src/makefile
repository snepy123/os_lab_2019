CC = gcc
CFLAGS = -Wall -Wextra

all: parallel_min_max zombie process_memory psum

parallel_min_max: parallel_min_max.c find_min_max.c find_min_max.h
	$(CC) $(CFLAGS) parallel_min_max.c find_min_max.c -o parallel_min_max

zombie: zombie.c
	$(CC) $(CFLAGS) zombie.c -o zombie

process_memory: process_memory.c
	$(CC) $(CFLAGS) process_memory.c -o process_memory

psum: parallel_sum.c sum_lib.c sum_lib.h
	$(CC) $(CFLAGS) parallel_sum.c sum_lib.c -o psum -pthread

clean:
	rm -f parallel_min_max zombie process_memory psum