#ifndef KVECTOR_H
#define KVECTOR_H

#include <cstddef>

class KVector {
public:
    class Iterator {
    public:
        int& operator*() const;
        Iterator& operator++();
        Iterator operator++(int);
        Iterator& operator--();
        Iterator operator--(int);
        Iterator operator+(std::ptrdiff_t offset) const;
        Iterator operator-(std::ptrdiff_t offset) const;
        std::ptrdiff_t operator-(const Iterator& other) const;
        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;
        bool operator<(const Iterator& other) const;
        bool operator>(const Iterator& other) const;
        bool operator<=(const Iterator& other) const;
        bool operator>=(const Iterator& other) const;

    private:
        explicit Iterator(int* pointer);
        int* pointer_;
        friend class KVector;
    };

    KVector();
    KVector(const KVector& other);
    KVector& operator=(const KVector& other);
    ~KVector();

    void push_back(int value);
    void pop_back();
    std::size_t size() const;
    bool empty() const;
    int& at(std::size_t index);
    const int& at(std::size_t index) const;

    Iterator begin();
    Iterator end();

private:
    void reserve(std::size_t new_capacity);

    int* data_;
    std::size_t size_;
    std::size_t capacity_;
};

#endif
