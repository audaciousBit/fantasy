//TODO : Verify if INCOMPLETE
#ifndef LLC_HPP
#define LLC_HPP

template<class NodeTypeLL>
class NodeLLC {
public:
    NodeTypeLL data;
    NodeLLC *link;

    NodeLLC();

    explicit NodeLLC(NodeTypeLL data);
};

/*Implementation of Linked List Data Structure*/
template<typename _typeLL>
class LinkedList {
    NodeLLC<_typeLL> *head;

public:
    /*Creates an empty Linked List*/
    LinkedList();

    /*Checks if list is empty*/
    bool emptyCheck();

    /*Prints whole Linked list in the console*/
    void printer();

    /*Countes number of nodes in the list*/
    int counter();

    /*Push data at the end*/
    void pushEnd(_typeLL data);

    /*Push data at the Beginning*/
    void pushBeg(_typeLL data);

    /*Push data at specific Index*/
    void pushPos(_typeLL data, int pos);

    /*Delete data from the Beginning*/
    void deleteBeg();

    /*Delete data from the End*/
    void deleteEnd();

    /*Delete data from Specific Index*/
    void deletePos(int pos);

    /*Get data of the head node*/
    _typeLL getHead();

    // TODO : Complete sorting the linked list
    void sort();
};

#include"Singly_Linked_List.tpp"
#endif // !LLC_HPP
