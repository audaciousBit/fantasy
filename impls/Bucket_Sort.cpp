#ifndef BSV_CPP
#define BSV_CPP

#include"Bucket_Sort.hpp"

#include "Singly_Linked_List.hpp"

void BucketSortVector(std::vector<unsigned int> *&arr) {
    //TODO
}

void BucketSortLinkedList(std::vector<unsigned int> *&arr) {
    const int max = *std::max_element((*arr).begin(), (*arr).end());
    const auto bucket = new std::vector<LinkedList<unsigned int> >(10);
    //Iterating with different radix
    for (size_t rad = 1; (max / rad) > 0; rad *= 10) {
        //Inserting elements in Buckets
        for (size_t i = 0; i < arr->size(); i++) {
            (*bucket)[(*arr)[i] / rad % 10].pushEnd((*arr)[i]);
        }
        //Sorting Every Bucket ..........Don't know if needed in radix sort
        for (size_t i = 0; i < (*bucket).size(); i++) {
            (*bucket)[i].sort(); /////Remember to complete node_sorter()
        }

        //Generating new arr from buckets
        for (size_t i = 0; i < (*arr).size(); i++) {
        }
    }
    free(bucket);
}

#endif // !BSV_CPP
