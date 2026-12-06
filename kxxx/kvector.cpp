#include "kvector.h"

#include <stdexcept>

KVector::Iterator::Iterator(int* pointer)
    : pointer_(pointer) {
}

int& KVector::Iterator::operator*() const {
    return *pointer_;
}

KVector::Iterator& KVector::Iterator::operator++() {
    ++pointer_;
    return *this;
}

KVector::Iterator KVector::Iterator::operator++(int) {
    Iterator old(*this);
    ++pointer_;
    return old;
}

KVector::Iterator& KVector::Iterator::operator--() {
    --pointer_;
    return *this;
}

KVector::Iterator KVector::Iterator::operator--(int) {
    Iterator old(*this);
    --pointer_;
    return old;
}

KVector::Iterator KVector::Iterator::operator+(std::ptrdiff_t offset) const {
    return Iterator(pointer_ + offset);
}

KVector::Iterator KVector::Iterator::operator-(std::ptrdiff_t offset) const {
    return Iterator(pointer_ - offset);
}

std::ptrdiff_t KVector::Iterator::operator-(const Iterator& other) const {
    return pointer_ - other.pointer_;
}

bool KVector::Iterator::operator==(const Iterator& other) const {
    return pointer_ == other.pointer_;
}

bool KVector::Iterator::operator!=(const Iterator& other) const {
    return pointer_ != other.pointer_;
}

bool KVector::Iterator::operator<(const Iterator& other) const {
    return pointer_ < other.pointer_;
}

bool KVector::Iterator::operator>(const Iterator& other) const {
    return pointer_ > other.pointer_;
}

bool KVector::Iterator::operator<=(const Iterator& other) const {
    return pointer_ <= other.pointer_;
}

bool KVector::Iterator::operator>=(const Iterator& other) const {
    return pointer_ >= other.pointer_;
}

KVector::KVector()
    : data_(nullptr), size_(0), capacity_(0) {
}

KVector::KVector(const KVector& other)
    : data_(nullptr), size_(0), capacity_(0) {
    if (other.capacity_ != 0) {
        data_ = new int[other.capacity_];
        capacity_ = other.capacity_;
    }

    for (std::size_t i = 0; i < other.size_; ++i) {
        data_[i] = other.data_[i];
    }
    size_ = other.size_;
}

KVector& KVector::operator=(const KVector& other) {
    if (this == &other) {
        return *this;
    }

    int* new_data = nullptr;
    if (other.capacity_ != 0) {
        new_data = new int[other.capacity_];
        for (std::size_t i = 0; i < other.size_; ++i) {
            new_data[i] = other.data_[i];
        }
    }

    delete[] data_;
    data_ = new_data;
    size_ = other.size_;
    capacity_ = other.capacity_;

    return *this;
}

KVector::~KVector() {
    delete[] data_;
}

void KVector::reserve(std::size_t new_capacity) {
    if (new_capacity <= capacity_) {
        return;
    }

    int* new_data = new int[new_capacity];
    for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }

    // 扩容会申请新数组，因此原数组中的迭代器会失效。
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

void KVector::push_back(int value) {
    if (size_ == capacity_) {
        // 第一次扩容到 1，之后每次将容量扩大为原来的 2 倍。
        const std::size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
        reserve(new_capacity);
    }

    data_[size_] = value;
    ++size_;
}

void KVector::pop_back() {
    if (empty()) {
        throw std::out_of_range("KVector::pop_back on empty vector");
    }

    --size_;
}

std::size_t KVector::size() const {
    return size_;
}

bool KVector::empty() const {
    return size_ == 0;
}

int& KVector::at(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("KVector::at index out of range");
    }

    return data_[index];
}

const int& KVector::at(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("KVector::at index out of range");
    }

    return data_[index];
}

KVector::Iterator KVector::begin() {
    return Iterator(data_);
}

KVector::Iterator KVector::end() {
    return Iterator(data_ + size_);
}
