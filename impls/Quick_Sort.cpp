#ifndef QS_CPP
#define QS_CPP

#include"Quick_Sort.hpp"

void Swap(int *arr, int from, int to) {
    arr[from] = arr[from] + arr[to];
    arr[to] = arr[from] - arr[to];
    arr[from] = arr[from] - arr[to];
}

int Sorter(int *arr, int first, int last) {
    const auto pivot = arr[last];
    int prev = first - 1;
    for (int iter = first; iter < last; iter++) {
        if (arr[iter] < pivot) {
            prev++;
            Swap(arr, iter, prev);
        }
    }
    Swap(arr, prev + 1, last);
    return prev + 1;
}

void QuickSort(int *arr, const int first, const int last) {
    if (first < last) {
        const auto pivot = Sorter(arr, first, last);
        QuickSort(arr, first, pivot - 1);
        QuickSort(arr, pivot + 1, last);
    }
}
#endif //!QS_CPP
