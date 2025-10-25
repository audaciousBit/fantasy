#ifndef LL_CPP
#define LL_CPP

#include"Linked_List.hpp"

bool emptyCheck(const NodeLL *start) {
    if (start->data == 0 || start->link == nullptr) {
        cout1("\nThe List is Empty\n");
        return true;
    }
    return false;
}

int counter(const NodeLL *start) {
    const auto *ptr = start;
    int counter = 0;
    if (emptyCheck(start)) {
        return 0;
    }
    while (ptr != nullptr) {
        counter++;
        ptr = ptr->link;
    }
    return counter;
}

void printer(const NodeLL *start) {
    const NodeLL *temp = start;
    if (emptyCheck(start)) {
        return;
    }
    int node_num = counter(start);
    for (int i = 0; i < node_num; i++) {
        if (i == 0) {
            cout1("\n");
            cout1("=>   " + std::to_string(temp->data));
            temp = temp->link;
            continue;
        }
        cout1(" -> " + std::to_string(temp->data));
        temp = temp->link;
    }
}

void pushEnd(NodeLL *start, const int data) {
    NodeLL *ptr = start, *temp = new NodeLL;
    temp->data = data;
    temp->link = nullptr;
    while (ptr->link != nullptr) {
        ptr = ptr->link;
    }
    ptr->link = temp;
}

void pushBeg(NodeLL **start, const int data) {
    auto *temp = new NodeLL;
    temp->data = data;
    temp->link = *start;
    *start = temp;
}

void pushPos(NodeLL *start, const int pos, const int data) {
    if (emptyCheck(start)) {
        cout1("Try using \"node_push_at_beg\" or \"node_push_at_end\" function");
        return;
    }
    const int node_count = counter(start);
    if (pos > node_count) {
        cout2("\nThe Current Max Length of the LIST is:- ", node_count);
        return;
    }
    NodeLL *starter = start;
    if (pos == 1) {
        pushBeg(&start, data);
        return;
    }
    const auto temp = new NodeLL;
    auto prev_temp = new NodeLL, next_temp = new NodeLL;
    int test = 0;
    if (pos == node_count) {
        test = 1;
    }
    for (int i = 1; i < node_count + test; i++) {
        if (i == pos - 1) {
            prev_temp = starter;
        } else if (i == pos) {
            next_temp = starter;
        }
        starter = starter->link;
    }
    temp->data = data;
    temp->link = next_temp;
    prev_temp->link = temp;
    free(prev_temp);
}

void deleteBeg(NodeLL **start) {
    if (emptyCheck(*start)) {
        return;
    }
    NodeLL *temp = *start;
    *start = temp->link;
    free(temp);
}

void deleteEnd(NodeLL *start) {
    if (emptyCheck(start)) {
        return;
    }
    NodeLL *temp = start, *prev = new NodeLL;
    const int node_num = counter(start);
    for (int i = 1; i < node_num; i++) {
        if (i == node_num - 1) {
            prev = temp;
        }
        temp = temp->link;
    }
    delete prev->link;
    prev->link = nullptr;
    free(temp);
    free(prev);
}

void deletePos(NodeLL *start, int pos) {
    if (emptyCheck(start)) {
        return;
    }
    const auto node_count = counter(start);
    if (pos > node_count) {
        cout2("\nThe Current Max Length of the LIST is:- ", node_count);
        return;
    }
    if (pos == 1) {
        cout1("\nTry Using \"node_delete_beg\" function");
        return;
    }
    if (pos == node_count) {
        deleteEnd(start);
        return;
    }
    const auto *temp = new NodeLL;
    auto *prev_temp = new NodeLL, *next_temp = new NodeLL;
    for (int i = 1; i < node_count; i++) {
        if (i == pos - 1) {
            prev_temp = start;
            temp = start->link;
            next_temp = temp->link;
            break;
        }
        start = start->link;
    }
    prev_temp->link = next_temp;
    delete temp;
    free(prev_temp);
}
#endif //!LL_CPP
