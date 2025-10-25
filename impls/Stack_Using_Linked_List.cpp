#ifndef S_U_L_L_CPP
#define S_U_L_L_CPP
#include "Stack_Using_Linked_List.hpp"

template<typename type>
StackLinkedList<type>::StackLinkedList() = default;

template<typename type>
bool StackLinkedList<type>::isEmpty() {
    if (this->list.Empty_check()) {
        return true;
    }
    return false;
}

template<typename type>
void StackLinkedList<type>::push(type data) {
    this->list.node_push_at_beg(data);
}

template<typename type>
void StackLinkedList<type>::pop() {
    this->list.node_delete_beg();
}

template<typename type>
type StackLinkedList<type>::peek() {
    return this->list.get_head();
}
#endif //!S_U_L_L_CPP
