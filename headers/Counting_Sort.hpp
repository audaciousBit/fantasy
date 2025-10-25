#ifndef CS_HPP
#define CS_HPP

#include "../MY_STDS.hpp"

template<class Ty = int>
/*Implementation of Counting Sort Algorithm*/
std::vector<Ty> *countingSort(std::vector<Ty> *arr);

#include"Counting_Sort.tpp"

template std::vector<int> *countingSort<int>(std::vector<int> *arr);

template std::vector<char> *countingSort<char>(std::vector<char> *arr);

// TODO : Check if it's working or not (Just a doubt)
/*Implementation of Counting Sort Algorithm Specifically for Radix Sort Algorithm*/
std::vector<unsigned int> *countingSortRadixSort(std::vector<unsigned int> *arr, int rad);
#endif // !CS_HPP
