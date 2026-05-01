#ifndef VECTOR_CONST_ITERATOR_HPP
#define VECTOR_CONST_ITERATOR_HPP
#include <iterator>
#include <cstddef>
#include "iterators_vector.hpp"
 
template<class T>
class const_iterators_vector {
public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = T;
    using pointer = const T*;
    using reference = const T&;
 
private:
    pointer ptr_;
 
public:
    explicit const_iterators_vector(pointer ptr = nullptr) : ptr_(ptr) {}
 
    const_iterators_vector(const iterators_vector<T>& it) : ptr_(it.data()) {}
 
    reference operator*() const {
        return *ptr_;
    }
    pointer operator->() const {
        return ptr_;
    }
    reference operator[](ptrdiff_t n) const {
        return ptr_[n];
    }
 
    const_iterators_vector& operator++() {
        ++ptr_;
        return *this;
    }
    const_iterators_vector operator++(int) {
        const_iterators_vector tmp = *this;
        ++ptr_;
        return tmp;
    }
    const_iterators_vector& operator--() {
        --ptr_;
        return *this;
    }
    const_iterators_vector operator--(int) {
        const_iterators_vector tmp = *this;
        --ptr_;
        return tmp;
    }
 
    const_iterators_vector operator+(ptrdiff_t n) const {
        return const_iterators_vector(ptr_ + n);
    }
    const_iterators_vector operator-(ptrdiff_t n) const {
        return const_iterators_vector(ptr_ - n);
    }
    const_iterators_vector& operator+=(ptrdiff_t n) {
        ptr_ += n;
        return *this;
    }
    const_iterators_vector& operator-=(ptrdiff_t n) {
        ptr_ -= n;
        return *this;
    }
 
    ptrdiff_t operator-(const const_iterators_vector& other) const {
        return ptr_ - other.ptr_;
    }
 
    bool operator==(const const_iterators_vector& other) const {
        return ptr_ == other.ptr_;
    }
    bool operator!=(const const_iterators_vector& other) const {
        return ptr_ != other.ptr_;
    }
    bool operator<(const const_iterators_vector& other) const {
        return ptr_ < other.ptr_;
    }
    bool operator>(const const_iterators_vector& other) const {
        return ptr_ > other.ptr_;
    }
    bool operator<=(const const_iterators_vector& other) const {
        return ptr_ <= other.ptr_;
    }
    bool operator>=(const const_iterators_vector& other) const {
        return ptr_ >= other.ptr_;
    }
 
    bool operator==(const iterators_vector<T>& other) const {
        return ptr_ == other.data();
    }
    bool operator!=(const iterators_vector<T>& other) const {
        return ptr_ != other.data();
    }
};
 
template<class T>
const_iterators_vector<T> operator+(ptrdiff_t n, const const_iterators_vector<T>& it) {
    return it + n;
}
 
#endif