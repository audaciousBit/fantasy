#ifndef SA_HPP
#define SA_HPP

#include"../MY_STDS.hpp"

/*Implementation of Stack Data Structure using Array*/
template<typename _type, size_t size>
class Stack {
    _type stack[size];
    int peek;

public:
    Stack() {
        this->peek = -1;
    }

    ~Stack() {
        delete this;
    }

    bool isEmpty();

    bool isFull(); // TODO : Not Implemented
    void push(_type data);

    void pop();

    _type Peek();

    void Printer();
};
#endif //!SA_HPP
