#ifndef SA_CPP
#define SA_CPP
#include"Stack_Array.hpp"

template<typename type, size_t size>
bool Stack<type, size>::isEmpty() {
    if (this->peek == -1) {
        return true;
    }
    return false;
}

template<typename type, size_t size>
bool Stack<type, size>::isFull() {
    //TODO
    return false;
}

template<typename type, size_t size>
void Stack<type, size>::push(type data) {
    ++this->peek;
    this->stack[this->peek] = data;
}

template<typename type, size_t size>
void Stack<type, size>::pop() {
    this->stack[this->peek] = 0;
    --this->peek;
}

template<typename type, size_t size>
type Stack<type, size>::Peek() {
    return this->stack[this->peek];
}

template<typename type, size_t size>
void Stack<type, size>::Printer() {
    int num = 0;
    int temp_top = this->peek;
    while (temp_top != -1) {
        cout4("Element No. ", num++, " is :- ", this->stack[temp_top--]);
    }
}
#endif //!SA_CPP
