#ifndef S_U_L_L_HPP
#define S_U_L_L_HPP

#include"../MY_STDS.hpp"
#include "Singly_Linked_List.hpp"

/*Implementation of Stack Data Structure using Linked List*/
template<typename _type = int>
class StackLinkedList {
    LinkedList<_type> list;

public:
    StackLinkedList();

    bool isEmpty();

    void push(_type data);

    void pop();

    _type peek();
};
#endif //!S_U_L_L_HPP
