#ifndef TRIE_HPP
#define TRIE_HPP
#include"../MY_STDS.hpp"

/*Implementation of Trie Data Structure*/
class TrieNode {
    char data = ' ';
    bool end;
    std::vector<TrieNode *> next;

    void *operator new(size_t size) {
        return (void *) malloc(size);
    };

    void operator delete(void *) {
    };

    void *operator new[](size_t) noexcept;

    void operator delete[](void *) {
    };

    TrieNode() {
        this->end = false;
    }

    explicit TrieNode(char data, bool end = false) {
        this->data = data;
        this->end = end;
    }

public:
    friend class trie;
};

class trie {
    TrieNode root;
    size_t max_height = 0; // It Counts Root Node as First Node
public:
    explicit trie(const std::vector<std::string> &list_of_string);

    void deleteData(std::string data);

    // HIGHTODO : Don't know the problem, Debug the code
    void insertData(std::string data);

    // TODO : Count Number of Words in a Trie
    int countWords();

    // TODO : Function to print Trie as Tree on Command Line
    void trieVisualGenerator(std::vector<std::string> &datas, std::vector<std::string> &slashes, TrieNode current_node,
                             int level = 1);
};

#endif //!TRIE_HPP
