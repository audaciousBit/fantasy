#ifndef TRIE_CPP
#define TRIE_CPP
#include "Trie.hpp"

trie::trie(const std::vector<std::string> &list_of_string) {
    for (const std::string &data: list_of_string) {
        this->insertData(data);
    }
}

void trie::deleteData(const std::string data) {
    //TODO
}

void trie::insertData(std::string data) {
    const size_t data_size = data.size();
    this->max_height = (data_size + 1) * (this->max_height < data_size) + this->max_height * (
                           this->max_height >= data_size);
    TrieNode *temp = &this->root;
    for (size_t i = 0; i < data_size; i++) {
        const size_t size_next = temp->next.size();
        const bool end_parser = true * (i + 1 >= data_size);
        if (size_next == 0) {
            auto *newNode = new TrieNode(data[i], end_parser);
            temp->next.push_back(newNode);
            temp = newNode;
            free(newNode);
            continue;
        }
        bool if_there = false;
        size_t stored_index = 0;
        for (size_t j = 0; j < size_next; j++) {
            if_there = data[i] == temp->next[j]->data;
            stored_index = j * (if_there);
            if (if_there) {
                break;
            }
        }
        if (!if_there) {
            auto *newNode = new TrieNode(data[i], end_parser);
            temp->next.push_back(newNode);
            temp = newNode;
            free(newNode);
        } else {
            temp->next[stored_index]->end = 1 * temp->next[stored_index]->end + end_parser * !temp->next[stored_index]->
                                            end;
            temp = temp->next[stored_index];
        }
    }
}

int trie::countWords() {
    //TODO
    return 0;
}

void trie::trieVisualGenerator(std::vector<std::string> &datas, std::vector<std::string> &slashes,
                               TrieNode current_node, int level) {
    //TODO
    /*if (this->max_height) {
        std::cout << "The Trie is Empty";
    }
    std::vector<std::string> level(this->max_height), slashes(this->max_height - 1);
    this->trieVisualGenerator(level, slashes, this->root);
    size_t sizee = level.size();
    for (size_t j = 0; j < sizee; j++) {
        std::cout << slashes[j] << "\n";
        std::cout << level[j] << "\n";
    }
    return;*/
}


#endif //!TRIE_CPP
