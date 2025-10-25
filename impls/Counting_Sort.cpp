#ifndef CS_CPP
#define CS_CPP

#include"Counting_Sort.hpp"

std::vector<unsigned int> *countingSortRadixSort(std::vector<unsigned int> *arr, const int rad) {
    std::vector<unsigned int> count_arr(10, 0);
    for (int i = 0; i < arr->size(); i++) {
        ++count_arr[(*arr)[i] / rad % 10];
    }
    for (int i = 0; i < 10; i++) {
        if ((i - 1) == -1) {
            continue;
        }
        count_arr[i] += count_arr[i - 1];
    }

    const auto temp_arr = new std::vector<unsigned int>(arr->size());
    for (auto i = arr->rbegin(); i != arr->rend(); ++i) {
        (*temp_arr)[--count_arr[*i / rad % 10]] = *i;
    }
    return temp_arr;
}

#endif // !CS_CPP
