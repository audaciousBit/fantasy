#ifndef DLL_HPP
#define DLL_HPP

template<typename _nodeTypeDLL>
class NodeDLL {
    _nodeTypeDLL data;
    NodeDLL *prev;
    NodeDLL *next;

public:
    NodeDLL();

    NodeDLL(_nodeTypeDLL data);

    template<typename type>
    friend class DoublyLinkedList;
};

template<typename _typeDLL = int>
class DoublyLinkedList {
    NodeDLL<_typeDLL> *head;

public:
    /*Creates an empty Doubly Linked List*/
    DoublyLinkedList();

    /*Checks if list is empty*/
    bool emptyCheck();

    /*Prints whole Linked list in the console*/
    void printer();

    /*Counts number of nodes in the list*/
    int counter();

    /*Push data at the end*/
    void pushEnd(_typeDLL data);

    /*Push data at the Beginning*/
    void pushBeg(_typeDLL data);

    /*Push data at specific Index*/
    void pushPos(_typeDLL data, int pos);

    /*Delete data from the Beginning*/
    void deleteBeg();

    /*Delete data from the End*/
    void deleteEnd();

    /*Delete data from Specific Index*/
    void deletePos(int pos);

    /*Get data of the head NodeLL*/
    _typeDLL getHead();
};

#include"Doubly_Linked_List.tpp"
#endif //!DLL_HPP
