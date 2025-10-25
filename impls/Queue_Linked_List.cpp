#ifndef QLL_CPP
#define QLL_CPP
#include"Queue_Linked_List.hpp"

template<typename _typeQueue>
void Queue<_typeQueue>::push(_typeQueue data) {
    this->queue.pushEnd(data);
}

template<typename _typeQueue>
void Queue<_typeQueue>::pop() {
    this->queue.deleteBeg();
}

template<typename _typeQueue>
int Queue<_typeQueue>::size() {
    return this->queue.counter();
}

template<typename _typeQueue>
void Queue<_typeQueue>::printer() {
    this->queue.printer();
}
#endif //!QLL_CPP
