#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
#include "sum_lib.h"  // Подключаем нашу библиотеку

struct SumArgs {
    int *array;
    int begin;
    int end;
};

void *ThreadSum(void *args) {
    struct SumArgs *sum_args = (struct SumArgs *)args;
    int *result = malloc(sizeof(int));
    *result = Sum(sum_args->array, sum_args->begin, sum_args->end);
    return (void *)result;
}

int main(int argc, char **argv) {
    int num_threads = 1;
    int seed = 42;
    int array_size = 1000000;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--threads_num") == 0) num_threads = atoi(argv[++i]);
        else if (strcmp(argv[i], "--seed") == 0) seed = atoi(argv[++i]);
        else if (strcmp(argv[i], "--array_size") == 0) array_size = atoi(argv[++i]);
    }

    srand(seed);
    int *array = malloc(array_size * sizeof(int));
    for (int i = 0; i < array_size; i++) {
        array[i] = rand() % 100;
    }

    pthread_t *threads = malloc(num_threads * sizeof(pthread_t));
    struct SumArgs *args = malloc(num_threads * sizeof(struct SumArgs));
    int chunk_size = array_size / num_threads;

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int i = 0; i < num_threads; i++) {
        args[i].array = array;
        args[i].begin = i * chunk_size;
        args[i].end = (i == num_threads - 1) ? array_size : (i + 1) * chunk_size;
        pthread_create(&threads[i], NULL, ThreadSum, &args[i]);
    }

    long long total_sum = 0;
    for (int i = 0; i < num_threads; i++) {
        void *thread_result;
        pthread_join(threads[i], &thread_result);
        total_sum += *(int *)thread_result;
        free(thread_result);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_spent = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("Sum: %lld\n", total_sum);
    printf("Time: %f seconds\n", time_spent);

    free(array);
    free(threads);
    free(args);
    return 0;
}