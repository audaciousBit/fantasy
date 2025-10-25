#ifndef RS_CPP
#define RS_CPP

#include"Radix_Sort.hpp"
#include "Counting_Sort.hpp"

std::vector<unsigned int> *RadixSortBucket(std::vector<int> *arr) {
    return nullptr;
}

std::vector<unsigned int> *RadixSortCountingSort(std::vector<unsigned int> *arr) {
    const auto max = *std::max_element(arr->begin(), arr->end());
    std::vector<unsigned int> *output = arr;
    for (int rad = 1; max / rad > 0; rad *= 10) {
        output = countingSortRadixSort(output, rad);
    }
    return output;
}

std::vector<unsigned int> *RadixSortSigned(std::vector<int> *arr) {
    return nullptr;
}

#endif // !RS_CPP
