#ifndef VECTOR_ITERATOR_HPP
#define VECTOR_ITERATOR_HPP
#include <iterator>
#include <cstddef>

template<class T>
class const_iterators_vector;

template<class T>
class iterators_vector {
public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = T;
    using pointer = T*;
    using reference = T&;

private:
    pointer ptr_;

public:
    explicit iterators_vector(pointer ptr = nullptr) : ptr_(ptr) {}

    pointer data() const {
        return ptr_;
    }

    reference operator*() const {
        return *ptr_;
    }
    pointer operator->() const {
        return ptr_;
    }
    reference operator[](ptrdiff_t n) const {
        return ptr_[n];
    }

    iterators_vector& operator++() {
        ++ptr_;
        return *this;
    }
    iterators_vector operator++(int) {
        iterators_vector tmp = *this;
        ++ptr_;
        return tmp;
    }
    iterators_vector& operator--() {
        --ptr_;
        return *this;
    }
    iterators_vector operator--(int) {
        iterators_vector tmp = *this;
        --ptr_;
        return tmp;
    }

    iterators_vector operator+(ptrdiff_t n) const {
        return iterators_vector(ptr_ + n);
    }
    iterators_vector operator-(ptrdiff_t n) const {
        return iterators_vector(ptr_ - n);
    }
    iterators_vector& operator+=(ptrdiff_t n) {
        ptr_ += n;
        return *this;
    }
    iterators_vector& operator-=(ptrdiff_t n) {
        ptr_ -= n;
        return *this;
    }

    ptrdiff_t operator-(const iterators_vector& other) const {
        return ptr_ - other.ptr_;
    }

    bool operator==(const iterators_vector& other) const {
        return ptr_ == other.ptr_;
    }
    bool operator!=(const iterators_vector& other) const {
        return ptr_ != other.ptr_;
    }
    bool operator<(const iterators_vector& other) const {
        return ptr_ < other.ptr_;
    }
    bool operator>(const iterators_vector& other) const {
        return ptr_ > other.ptr_;
    }
    bool operator<=(const iterators_vector& other) const {
        return ptr_ <= other.ptr_;
    }
    bool operator>=(const iterators_vector& other) const {
        return ptr_ >= other.ptr_;
    }
};

template<class T>
iterators_vector<T> operator+(ptrdiff_t n, const iterators_vector<T>& it) {
    return it + n;
}

#endif