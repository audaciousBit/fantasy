#ifndef DLL_CPP
#define DLL_CPP

#include "../MY_STDS.hpp"
#include"Doubly_Linked_List.hpp"

template<typename _nodeTypeDLL>
NodeDLL<_nodeTypeDLL>::NodeDLL() {
    this->prev = nullptr;
    this->data = 0;
    this->next = nullptr;
}

template<typename _nodeTypeDLL>
NodeDLL<_nodeTypeDLL>::NodeDLL(_nodeTypeDLL data) {
    this->prev = nullptr;
    this->data = data;
    this->next = nullptr;
}

template<typename _typeDLL>
DoublyLinkedList<_typeDLL>::DoublyLinkedList() {
    this->head = NULL;
}

template<typename _typeDLL>
bool DoublyLinkedList<_typeDLL>::emptyCheck() {
    if (this->head == nullptr) {
        return true;
    }
    return false;
}

template<typename _typeDLL>
void DoublyLinkedList<_typeDLL>::printer() {
    if (this->Empty_check()) {
        cout1("The List is Empty");
        return;
    }
    cout1("=========================================");
    NodeDLL<_typeDLL> *temp = this->head;
    while (temp != nullptr) {
        cout2("-> ", temp->data);
        temp = temp->next;
    }
    cout1("=========================================");
}

template<typename _typeDLL>
int DoublyLinkedList<_typeDLL>::counter() {
    if (this->head == nullptr) {
        cout1("The List is Empty");
        return 0;
    }
    int countWords = 0;
    NodeDLL<_typeDLL> *temp = this->head;
    while (temp != nullptr) {
        countWords++;
        temp = temp->next;
    }
    return countWords;
}

template<typename _typeDLL>
void DoublyLinkedList<_typeDLL>::pushEnd(_typeDLL data) {
    if (this->Empty_check()) {
        this->pushBeg(data);
        return;
    }
    NodeDLL<_typeDLL> *header = this->head;
    while (header->next != nullptr) {
        header = header->next;
    }
    NodeDLL<_typeDLL> *temp = new NodeDLL<_typeDLL>(data);
    temp->prev = header;
    header->next = temp;
    return;
}

template<typename _typeDLL>
void DoublyLinkedList<_typeDLL>::pushBeg(_typeDLL data) {
    if (this->Empty_check()) {
        this->head = new NodeDLL<_typeDLL>();
        this->head->data = data;
        return;
    }
    NodeDLL<_typeDLL> *temp = new NodeDLL<_typeDLL>(data);
    this->head->prev = temp;
    temp->next = this->head;
    this->head = temp;
    return;
}

template<typename _typeDLL>
void DoublyLinkedList<_typeDLL>::pushPos(_typeDLL data, const int pos) {
    if (this->Empty_check() || pos == 1) {
        this->pushBeg(data);
        return;
    }
    if (pos == 1) {
        this->pushBeg(data);
        return;
    }
    const auto countWords = this->counter();
    if (pos > countWords) {
        this->pushEnd(data);
        return;
    }

    NodeDLL<_typeDLL> *temp = new NodeDLL<_typeDLL>(data);
    NodeDLL<_typeDLL> *header = this->head;
    NodeDLL<_typeDLL> *prev_node = nullptr;
    for (int i = 1; i < countWords; i++) {
        if (i == pos - 1) {
            prev_node = header;
            break;
        }
        header = header->next;
    }
    temp->next = prev_node->next;
    prev_node->next->prev = temp;
    prev_node->next = temp;
    temp->prev = prev_node;
}

template<typename _typeDLL>
void DoublyLinkedList<_typeDLL>::deleteBeg() {
    if (this->Empty_check()) {
        cout1("The List is Empty");
        return;
    }
    NodeDLL<_typeDLL> *temp = this->head;
    this->head = head->next;
    this->head->prev = nullptr;
    free(temp);
    temp = NULL;
    return;
}

template<typename _typeDLL>
void DoublyLinkedList<_typeDLL>::deleteEnd() {
    if (this->Empty_check()) {
        cout1("The List is Empty");
        return;
    }
    NodeDLL<_typeDLL> *header = this->head;
    while (header->next != nullptr) {
        header = header->next;
    }
    NodeDLL<_typeDLL> *second_last_node = header->prev;
    second_last_node->next = nullptr;
    free(header);
    header = NULL;
}

template<typename _typeDLL>
void DoublyLinkedList<_typeDLL>::deletePos(int pos) {
    if (this->Empty_check()) {
        cout1("The List is Empty");
        return;
    }
    int countWords = this->counter();
    if (pos == 1) {
        this->deleteBeg();
        return;
    }
    if (pos > countWords || pos == countWords) {
        this->deleteEnd();
        return;
    }
    NodeDLL<_typeDLL> *header = this->head, *prev_node = nullptr;
    for (int i = 1; i < countWords; i++) {
        if (i == pos - 1) {
            prev_node = header;
            break;
        }
        header = header->next;
    }
    NodeDLL<_typeDLL> *temp = prev_node->next;
    prev_node->next->next->prev = prev_node;
    prev_node->next = prev_node->next->next;
    free(temp);
    temp = NULL;
}

template<typename _typeDLL>
_typeDLL DoublyLinkedList<_typeDLL>::getHead() {
    return this->head->data;
}
#endif //!DLL_CPP
