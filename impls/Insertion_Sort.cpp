#ifndef IS_CPP
#define IS_CPP

#include"Insertion_Sort.hpp"

void Insertion_sort(std::vector<int> *arr) {
    for (int current = 1; current < arr->size(); current++) {
        const int key = (*arr)[current];
        int prev_from_key = current - 1;
        while (prev_from_key >= 0 && (*arr)[prev_from_key] > key) {
            (*arr)[prev_from_key + 1] = (*arr)[prev_from_key];
            --prev_from_key;
        }
        const int temp = prev_from_key + 1;
        (*arr)[temp] = key;
    }
}
#endif // !IS_CPP
