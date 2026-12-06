#include "klist.h"

#include <stdexcept>

KList::Node::Node(int node_value, Node* next_node)
    : value(node_value), next(next_node) {
}

KList::Iterator::Iterator(Node* node)
    : node_(node) {
}

int& KList::Iterator::operator*() const {
    return node_->value;
}

KList::Iterator& KList::Iterator::operator++() {
    if (node_ != nullptr) {
        node_ = node_->next;
    }
    return *this;
}

KList::Iterator KList::Iterator::operator++(int) {
    Iterator old(*this);
    ++(*this);
    return old;
}

bool KList::Iterator::operator==(const Iterator& other) const {
    return node_ == other.node_;
}

bool KList::Iterator::operator!=(const Iterator& other) const {
    return node_ != other.node_;
}

KList::KList()
    : head_(nullptr), size_(0) {
}

KList::KList(const KList& other)
    : head_(nullptr), size_(0) {
    copy_from(other);
}

KList& KList::operator=(const KList& other) {
    if (this == &other) {
        return *this;
    }

    clear();
    copy_from(other);
    return *this;
}

KList::~KList() {
    clear();
}

void KList::push_front(int value) {
    head_ = new Node(value, head_);
    ++size_;
}

void KList::pop_front() {
    if (empty()) {
        throw std::out_of_range("KList::pop_front on empty list");
    }

    Node* old_head = head_;
    head_ = head_->next;
    delete old_head;
    --size_;
}

std::size_t KList::size() const {
    return size_;
}

bool KList::empty() const {
    return head_ == nullptr;
}

KList::Iterator KList::begin() {
    return Iterator(head_);
}

KList::Iterator KList::end() {
    return Iterator(nullptr);
}

void KList::clear() {
    while (head_ != nullptr) {
        Node* old_head = head_;
        head_ = head_->next;
        delete old_head;
    }
    size_ = 0;
}

void KList::copy_from(const KList& other) {
    if (other.head_ == nullptr) {
        return;
    }

    Node* source = other.head_;
    Node* tail = nullptr;

    while (source != nullptr) {
        Node* new_node = new Node(source->value, nullptr);
        if (head_ == nullptr) {
            head_ = new_node;
        } else {
            tail->next = new_node;
        }
        tail = new_node;
        source = source->next;
        ++size_;
    }
}
