//INCOMPLETE
//This Code is from double linked list ....convert it to cicular linked list;
#ifndef CLL_HPP
#define CLL_HPP

#include "../MY_STDS.hpp"

template<typename _nodeTypeCLL>
class NodeCLL {
    _nodeTypeCLL data;
    NodeCLL *prev;
    NodeCLL *next;

public:
    NodeCLL();

    NodeCLL(_nodeTypeCLL data);

    template<typename type>
    friend class CircularLinkedList;
};

template<typename _typeCLL = int>
class CircularLinkedList {
    NodeCLL<_typeCLL> *head;

public:
    /*Creates an empty Circular Linked List*/
    CircularLinkedList();

    /*Checks if list is empty*/
    bool emptyCheck();

    /*Prints whole Linked list in the console*/
    void printer();

    /*Countes number of nodes in the list*/
    int counter();

    /*Push data at the end*/
    void pushEnd(_typeCLL data);

    /*Push data at the Beginning*/
    void pushBeg(_typeCLL data);

    /*Push data at specific Index*/
    void pushPos(_typeCLL data, int pos);

    NodeCLL<_typeCLL> *get_last();

    /*Delete data from the Beginning*/
    void deleteBeg();

    /*Delete data from the End*/
    void deleteEnd();

    /*Delete data from Specific Index*/
    void deletePos(int pos);

    /*Get data of the head NodeLL*/
    _typeCLL getHead();
};

#include"Circular_Linked_List.tpp"
#endif //!CLL_HPP
