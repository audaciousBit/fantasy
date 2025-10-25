#ifndef INTER_SEARCH_CPP
#define INTER_SEARCH_CPP

#include"Interpolation_Search.hpp"

int InterpolationSearch(int *arr, int size, int asked) {
    int l = 0, x = size - 1;
    while (l <= x && asked >= arr[l] && x <= arr[x]) {
        const int middle = (l + x) / 2;
        if (arr[middle] == asked) {
            return middle;
        }
        if (asked < arr[middle]) {
            x = middle - 1;
        } else {
            l = middle + 1;
        }
    }
    return -1;
}
#endif //!INTER_SEARCH_CPP
