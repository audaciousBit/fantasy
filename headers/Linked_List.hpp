#ifndef LL_HPP
#define LL_HPP

#include "../MY_STDS.hpp"

// TODO : Implement using C++ templates
typedef struct NodeLL {
    int data;
    NodeLL *link;
} NodeLL;

/*Checks if list is empty*/
bool emptyCheck(const NodeLL *start);

/*Counts number of nodes in the list*/
int counter(const NodeLL *start);

/*Prints whole Linked list in the console*/
void printer(const NodeLL *start);

/*Push data at the end*/
void pushEnd(NodeLL *start, int data);

/*Push data at the Beginning*/
void pushBeg(NodeLL **start, int data);

/*Push data at specific Index*/
void pushPos(NodeLL *start, int pos, int data);

/*Delete data from the Beginning*/
void deleteBeg(NodeLL **start);

/*Delete data from the End*/
void deleteEnd(NodeLL *start);

/*Delete data from Specific Index*/
void deletePos(NodeLL *start, int pos);
#endif //!LL_HPP


/* Use this comment when above todo is Done ==> "Get data of the head node"*/
