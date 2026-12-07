#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "find_min_max.h"

int main(int argc, char **argv) {
    if (argc < 2) return 1;
    
    FILE *f = fopen(argv[1], "r");
    if (!f) return 1;
    int arr[1000], size = 0;
    while (fscanf(f, "%d", &arr[size]) == 1) size++;
    fclose(f);

    int mid = size / 2;
    int use_files = (argc >= 3 && strcmp(argv[2], "by_files") == 0);
    int min_p, max_p, min_c, max_c;

    if (use_files) {
        // СИНХРОНИЗАЦИЯ ЧЕРЕЗ ФАЙЛЫ
        char fn_p[] = "/tmp/p_XXXXXX", fn_c[] = "/tmp/c_XXXXXX";
        int fd1 = mkstemp(fn_p), fd2 = mkstemp(fn_c);
        close(fd1); close(fd2);

        pid_t pid = fork();
        if (pid == 0) { // Ребенок
            GetMinMax(arr, mid, size, &min_c, &max_c);
            FILE *fc = fopen(fn_c, "w");
            fprintf(fc, "%d %d", min_c, max_c);
            fclose(fc);
            exit(0);
        }
        // Родитель
        GetMinMax(arr, 0, mid, &min_p, &max_p);
        FILE *fp = fopen(fn_p, "w");
        fprintf(fp, "%d %d", min_p, max_p);
        fclose(fp);
        
        wait(NULL);
        
        FILE *f1 = fopen(fn_p, "r"), *f2 = fopen(fn_c, "r");
        fscanf(f1, "%d %d", &min_p, &max_p);
        fscanf(f2, "%d %d", &min_c, &max_c);
        fclose(f1); fclose(f2);
        unlink(fn_p); unlink(fn_c);
    } else {
        // СИНХРОНИЗАЦИЯ ЧЕРЕЗ PIPE
        int fd[2];
        pipe(fd);
        pid_t pid = fork();
        if (pid == 0) { // Ребенок
            close(fd[0]);
            GetMinMax(arr, mid, size, &min_c, &max_c);
            char buf[64];
            sprintf(buf, "%d %d", min_c, max_c);
            write(fd[1], buf, strlen(buf));
            close(fd[1]);
            exit(0);
        }
        // Родитель
        close(fd[1]);
        GetMinMax(arr, 0, mid, &min_p, &max_p);
        char buf[64];
        read(fd[0], buf, sizeof(buf));
        sscanf(buf, "%d %d", &min_c, &max_c);
        close(fd[0]);
        wait(NULL);
    }

    int final_min = min_p < min_c ? min_p : min_c;
    int final_max = max_p > max_c ? max_p : max_c;
    printf("Min: %d\nMax: %d\n", final_min, final_max);
    return 0;
}