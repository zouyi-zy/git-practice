#ifndef KLIST_H
#define KLIST_H

#include <cstddef>

class KList {
private:
    struct Node {
        int value;
        Node* next;

        Node(int node_value, Node* next_node);
    };

public:
    class Iterator {
    public:
        int& operator*() const;
        Iterator& operator++();
        Iterator operator++(int);
        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;

    private:
        explicit Iterator(Node* node);
        Node* node_;
        friend class KList;
    };

    KList();
    KList(const KList& other);
    KList& operator=(const KList& other);
    ~KList();

    void push_front(int value);
    void pop_front();
    std::size_t size() const;
    bool empty() const;

    Iterator begin();
    Iterator end();

private:
    void clear();
    void copy_from(const KList& other);

    Node* head_;
    std::size_t size_;
};

#endif
