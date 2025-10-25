#ifndef CS_TPP
#define CS_TPP

#include "../MY_STDS.hpp"

template<class Ty>
std::vector<Ty> *countingSort(std::vector<Ty> *arr) {
    int max = *std::max_element(arr->begin(), arr->end());
    max = max + 1;
    std::vector<int> count_arr(max, 0);

    for (int i = 0; i < arr->size(); i++) {
        ++count_arr[(*arr)[i]];
    }
    for (int i = 0; i < max; i++) {
        int j = (i - 1) * ((i - 1) > -1);
        count_arr[i] += count_arr[j];
    }

    auto *temp_arr = new std::vector<Ty>(arr->size());
    for (auto i = arr->rbegin(); i != arr->rend(); ++i) {
        (*temp_arr)[--count_arr[*i]] = *i;
    }
    return temp_arr;
}
#endif // !CS_TPP
