#include "find_min_max.h"

void GetMinMax(const int *arr, int left, int right, int *min, int *max) {
    if (left >= right) return;
    
    *min = arr[left];
    *max = arr[left];
    
    for (int i = left + 1; i < right; ++i) {
        if (arr[i] < *min) *min = arr[i];
        if (arr[i] > *max) *max = arr[i];
    }
}