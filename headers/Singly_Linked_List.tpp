#ifndef LL_TPP
#define LL_TPP

#include"../MY_STDS.hpp"

#include"Singly_Linked_List.hpp"

/*NodeLLC Definition*/

/*Constructor for empty NodeLLC*/
template<class NodeTypeLL>
NodeLLC<NodeTypeLL>::NodeLLC() {
    this->data = 0;
    this->link = nullptr;
}

/*Constructor for NodeLLC with given data*/
template<class NodeTypeLL>
NodeLLC<NodeTypeLL>::NodeLLC(NodeTypeLL data) {
    this->data = data;
    this->link = nullptr;
}

/*Linked_list_classes Definition*/

/*Constructor for null Head for linked list*/
template<typename typeLL>
LinkedList<typeLL>::LinkedList() {
    this->head = nullptr;
}

/*Check if the list is empty or not*/
template<typename typeLL>
bool LinkedList<typeLL>::emptyCheck() {
    if (this->head == NULL) {
        return true;
    }
    return false;
}

/*Count number of Node_LLCs in Linked List */
template<typename typeLL>
int LinkedList<typeLL>::counter() {
    int countWords = 0;
    if (this->emptyCheck()) {
        cout1("The List is Empty");
        return countWords;
    }
    NodeLLC<typeLL> *temp = this->head;
    while (temp != nullptr) {
        countWords++;
        temp = temp->link;
    }
    return countWords;
}

/*Printes whole List*/
template<typename typeLL>
void LinkedList<typeLL>::printer() {
    if (this->emptyCheck()) {
        cout1("The List is Empty");
        return;
    }
    cout1("=========================================");
    const int num = this->counter();
    NodeLLC<typeLL> *temp = this->head;
    for (int i = 0; i < num; i++) {
        if (i == 0) {
            cout2("=> ", temp->data);
            temp = temp->link;
            continue;
        }
        cout2("-> ", temp->data);
        temp = temp->link;
    }
    cout1("=========================================");
}

/*Function to add NodeLL in end of the list*/
template<typename typeLL>
void LinkedList<typeLL>::pushEnd(typeLL data) {
    if (this->emptyCheck()) {
        this->head = new NodeLLC<typeLL>();
        this->head->data = data;
        return;
    }
    auto *temp = new NodeLLC<typeLL>(data);
    NodeLLC<typeLL> *header = this->head;
    while (header->link != NULL) {
        header = header->link;
    }
    header->link = temp;
}

template<class typeLL>
void LinkedList<typeLL>::pushBeg(typeLL data) {
    auto *temp = new NodeLLC<typeLL>(data);
    temp->link = this->head;
    this->head = temp;
}

/*Function to add NodeLL at given position in the list*/
template<class typeLL>
void LinkedList<typeLL>::pushPos(typeLL data, int pos) {
    if (this->emptyCheck()) {
        cout1("Currently List is Empty.... So adding at begnining");
        this->pushBeg(data);
        return;
    }
    if (pos == 1) {
        this->pushBeg(data);
        return;
    }
    int node_count = this->counter();
    if (pos > node_count) {
        this->pushEnd(data);
        return;
    }
    NodeLLC<typeLL> *header = this->head;
    NodeLLC<typeLL> *prev_temp = nullptr;
    auto *neww = new NodeLLC<typeLL>(data);
    for (int i = 1; i < node_count; i++) {
        if (i == pos - 1) {
            prev_temp = header;
            break;
        }
        header = header->link;
    }
    neww->link = header->link;
    prev_temp->link = neww;
}

/*Function to delete NodeLL from beginning of the list*/
template<typename typeLL>
void LinkedList<typeLL>::deleteBeg() {
    if (this->emptyCheck()) {
        cout1("The List is Empty");
        return;
    }
    NodeLLC<typeLL> *temp = this->head;
    this->head = temp->link;
    free(temp);
    temp = NULL;
}

/*Function to delete NodeLL from end of the list*/
template<typename typeLL>
void LinkedList<typeLL>::deleteEnd() {
    if (this->emptyCheck()) {
        cout1("The List is Empty");
        return;
    }
    NodeLLC<typeLL> *temp = this->head, *prev = new NodeLLC<typeLL>();
    int node_num = this->counter();
    for (int i = 1; i < node_num; i++) {
        if (i == node_num - 1) {
            prev = temp;
        }
        temp = temp->link;
    }
    delete prev->link;
    prev->link = NULL;
}

/*Function to delete NodeLL from given position in the list*/
template<typename typeLL>
void LinkedList<typeLL>::deletePos(int pos) {
    if (this->emptyCheck()) {
        cout1("The List is Empty");
        return;
    }
    int node_count = this->counter();
    if (pos > node_count) {
        cout2("\nThe Current Max Length of the LIST is:- ", node_count);
        return;
    }
    if (pos == 1) {
        this->deleteBeg();
        return;
    }
    if (pos == node_count || pos > node_count) {
        this->deleteEnd();
        return;
    }
    auto *temp = new NodeLLC<typeLL>();
    NodeLLC<typeLL> *prev_temp = nullptr, *next_temp = nullptr, *header = this->head;
    for (int i = 1; i < node_count + 1; i++) {
        if (i == pos - 1) {
            prev_temp = header;
            temp = header->link;
            next_temp = temp->link;
            break;
        }
        header = header->link;
    }
    prev_temp->link = next_temp;
    delete temp;
    temp = NULL;
}

/*Funtion to get data if first NodeLL*/
template<typename typeLL>
typeLL LinkedList<typeLL>::getHead() {
    return this->head->data;
}

template<typename typeLL>
void LinkedList<typeLL>::sort() {
    // Check google photos for reference to speed of alogrithm according to number of element
    /*switch (_typeQueue)
    {
        case ;

    default:
        break;
    }*/
    //Radix Sort (counting sort)

    //Get largest number in the list
    typeLL max = this->head->data;
    for (NodeLLC<typeLL> *iter = this->head->link; iter != nullptr; iter = iter->link) {
        max = max * (max > iter->data) + iter->data * !(max > iter->data);
    }

    //iterator for different radix
    NodeLLC<typeLL> *temp = this->head;
    for (int rad = 1; (max / rad) > 0; rad *= 10) {
        //Create a vector of radix
        auto *radix_arr = new std::vector<int>(10);
        while (temp != nullptr) {
            //Inserting element in radix_arr
            ++radix_arr->operator[]((temp->data * rad) % 10);
            temp = temp->link;
        }
        //Modifing radix_arr
        for (int i = 0; i < 10; i++) {
            if ((i - 1) == -1) {
                continue;
            }
            radix_arr->operator[](i) += radix_arr->operator[](i - 1);
        }
        //run counting sort on the radix vector
        //temp = countingSortRadixSort(radix_arr, rad);///////////////////////////////////uncomment it and check for the data types
        free(radix_arr);
    }
    this->head = temp;
}


#endif // !LL_TPP
