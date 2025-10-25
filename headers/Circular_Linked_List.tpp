#ifndef CLL_TPP
#define CLL_TPP

#include"../MY_STDS.hpp"
#include"Circular_Linked_List.hpp"

template<typename _nodeTypeCLL>
NodeCLL<_nodeTypeCLL>::NodeCLL() {
    this->prev = nullptr;
    this->data = 0;
    this->next = nullptr;
}

template<typename _nodeTypeCLL>
NodeCLL<_nodeTypeCLL>::NodeCLL(_nodeTypeCLL data) {
    this->prev = nullptr;
    this->data = data;
    this->next = nullptr;
}

template<typename _typeCLL>
CircularLinkedList<_typeCLL>::CircularLinkedList() {
    this->head = nullptr;
}

template<typename _typeCLL>
bool CircularLinkedList<_typeCLL>::emptyCheck() {
    if (this->head == nullptr) {
        return true;
    }
    return false;
}

template<typename _typeCLL>
void CircularLinkedList<_typeCLL>::printer() {
    if (this->emptyCheck()) {
        cout1("The List is Empty");
        return;
    }
    cout1("=========================================");
    NodeCLL<_typeCLL> *temp = this->head;
    while (temp->next != this->head) {
        cout2("-> ", temp->data);
        temp = temp->next;
    }
    cout2("-> ", temp->data);
    cout1("=========================================");
    return;
}

template<typename _typeCLL>
int CircularLinkedList<_typeCLL>::counter() {
    if (this->head == nullptr) {
        cout1("The List is Empty");
        return 0;
    }
    int countWords = 0;
    NodeCLL<_typeCLL> *temp = this->head;
    while (temp->next != this->head) {
        countWords++;
        temp = temp->next;
    }
    return countWords + 1;
}

template<typename _typeCLL>
void CircularLinkedList<_typeCLL>::pushEnd(_typeCLL data) {
    if (this->emptyCheck()) {
        this->pushBeg(data);
        return;
    }
    NodeCLL<_typeCLL> *header = this->get_last();
    NodeCLL<_typeCLL> *temp = new NodeCLL<_typeCLL>(data);
    temp->prev = header;
    header->next = temp;
    temp->next = this->head;
    this->head->prev = temp;
    return;
}

template<typename _typeCLL>
void CircularLinkedList<_typeCLL>::pushBeg(_typeCLL data) {
    if (this->emptyCheck()) {
        this->head = new NodeCLL<_typeCLL>();
        this->head->data = data;
        this->head->next = head;
        this->head->prev = head;
        return;
    }
    NodeCLL<_typeCLL> *temp = new NodeCLL<_typeCLL>(data);
    temp->prev = this->head->prev;
    temp->next = this->head;
    this->head->prev = temp;
    NodeCLL<_typeCLL> *header = this->get_last();
    header->next = temp;
    this->head = temp;
    return;
}

template<typename _typeCLL>
void CircularLinkedList<_typeCLL>::pushPos(_typeCLL data, int pos) {
    if (this->emptyCheck() || pos == 1) {
        this->pushBeg(data);
        return;
    }
    if (pos == 1) {
        this->pushBeg(data);
        return;
    }
    const int countWords = this->counter();
    if (pos > countWords) {
        this->pushEnd(data);
        return;
    }

    NodeCLL<_typeCLL> *temp = new NodeCLL<_typeCLL>(data);
    NodeCLL<_typeCLL> *header = this->head;
    NodeCLL<_typeCLL> *prev_node = nullptr;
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
    return;
}

template<typename _typeCLL>
void CircularLinkedList<_typeCLL>::deleteBeg() {
    if (this->emptyCheck()) {
        cout1("The List is Empty");
        return;
    }
    // TODO : Unknown, here were plain "////////////////////////////" lines in between function
    NodeCLL<_typeCLL> *last = this->get_last();
    NodeCLL<_typeCLL> *header = this->head;
    this->head = this->head->next;
    this->head->prev = header->prev;
    last->next = this->head;
    free(header);
    header = NULL;
    return;
}

template<typename _typeCLL>
void CircularLinkedList<_typeCLL>::deleteEnd() {
    if (this->emptyCheck()) {
        cout1("The List is Empty");
        return;
    }
    NodeCLL<_typeCLL> *header = this->head;
    while (header->next != this->head) {
        header = header->next;
    }
    NodeCLL<_typeCLL> *second_last_node = header->prev;
    second_last_node->next = this->head;
    this->head->prev = second_last_node;
    free(header);
    header = NULL;
    return;
}

template<typename _typeCLL>
void CircularLinkedList<_typeCLL>::deletePos(int pos) {
    if (this->emptyCheck()) {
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
    NodeCLL<_typeCLL> *header = this->head, *prev_node = nullptr;
    for (int i = 1; i < countWords; i++) {
        if (i == pos - 1) {
            prev_node = header;
            break;
        }
        header = header->next;
    }
    header = prev_node->next;
    prev_node->next->next->prev = prev_node;
    prev_node->next = prev_node->next->next;
    free(header);
    header = NULL;
}

template<typename _typeCLL>
_typeCLL CircularLinkedList<_typeCLL>::getHead() {
    return this->head->data;
}

template<typename _typeCLL>
NodeCLL<_typeCLL> *CircularLinkedList<_typeCLL>::get_last() {
    return this->head->prev;
}

#endif //!CLL_TPP
