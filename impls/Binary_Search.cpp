#ifndef BS_CPP
#define BS_CPP

#include"Binary_Search.hpp"

int BinarySearchIterative(const int *arr, const int size, const int asked) {
    int l = 0, x = size - 1;
    while (l <= x) {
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

int BinarySearchRecursive(int *arr, const int l, const int r, const int asked) {
    const int x = r - 1;
    if (l <= r) {
        const int mid = (l + x) / 2;
        if (asked == arr[mid]) {
            return mid;
        }
        if (asked < arr[mid]) {
            return BinarySearchRecursive(arr, l, mid - 1, asked);
        }
        return BinarySearchRecursive(arr, mid + 1, r, asked);
    }
    return -1;
}
#endif //!BS_CPP
