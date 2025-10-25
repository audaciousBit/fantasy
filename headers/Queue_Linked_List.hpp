#ifndef QLL_HPP
#define QLL_HPP

#include"../MY_STDS.hpp"
#include "Singly_Linked_List.hpp"

template<typename _typeQueue = int>
/*Implementation of Queue Data Structure using Linked List*/
class Queue {
    LinkedList<_typeQueue> queue;

public:
    Queue() = default;

    void push(_typeQueue data);

    void pop();

    int size();

    void printer();
};
#endif //!QLL_HPP
