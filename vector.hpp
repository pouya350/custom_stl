#ifndef VECTOR_VECTOR_H
#define VECTOR_VECTOR_H
#include <iostream>
#include <initializer_list>
#include <stdexcept>
#include <utility>
#include <algorithm>
#include <cstdint>
#include "iterators_vector.hpp"
#include "vector_const_iterator.hpp"

template <class T>
class Vector {
private:
    T* data_;
    size_t size_;
    size_t capacity_;
    T* allocate(size_t n) {
        if (n == 0) return nullptr;
        return reinterpret_cast<T*>(new uint8_t[n * sizeof(T)]);
    }
    void deallocate(T* ptr) noexcept {
        delete[] reinterpret_cast<uint8_t*>(ptr);
    }
public:
    using value_type = T;
    using iterator = iterators_vector<T>;
    using const_iterator = const_iterators_vector<T>;

    Vector() noexcept;
    explicit Vector(size_t n);
    Vector(size_t n, const T& val);
    Vector(const Vector& other);
    Vector(Vector&& other) noexcept;
    Vector(std::initializer_list<T> init);
    ~Vector();
    Vector& operator=(const Vector& other);
    Vector& operator=(Vector&& other) noexcept;
    T& at(size_t index);
    const T& at(size_t index) const;
    T& operator[](size_t index) noexcept;
    const T& operator[](size_t index) const noexcept;
    T& front();
    const T& front() const;
    T& back();
    const T& back() const;

    iterator begin() noexcept;
    iterator end() noexcept;
    const_iterator begin() const noexcept;
    const_iterator end() const noexcept;
    const_iterator cbegin() const noexcept;
    const_iterator cend() const noexcept;

    size_t size() const noexcept;
    size_t capacity() const noexcept;
    bool empty() const noexcept;
    void reserve(size_t new_capacity);
    void resize(size_t new_size);
    void resize(size_t new_size, const T& val);
    void shrink_to_fit();
    void clear() noexcept;

    void push_back(const T& value);
    void push_back(T&& value);
    void pop_back() noexcept;
    void swap(Vector& other) noexcept;

    bool operator==(const Vector& other) const;
    bool operator!=(const Vector& other) const;
    bool operator<(const Vector& other) const;
    bool operator>(const Vector& other) const;
    bool operator<=(const Vector& other) const;
    bool operator>=(const Vector& other) const;
};


template<class T>
Vector<T>::Vector() noexcept : data_(nullptr), size_(0), capacity_(0) {}

template<class T>
Vector<T>::Vector(size_t n) : size_(n), capacity_(n) {
    data_ = allocate(capacity_);
    size_t constructed = 0;
    try {
        for (; constructed < size_; ++constructed) {
            new (data_ + constructed) T();
        }
    } catch (...) {
        for (size_t i = 0; i < constructed; ++i) {
            data_[i].~T();
        }
        deallocate(data_);
        throw;
    }
}

template<class T>
Vector<T>::Vector(size_t n, const T& val) : size_(n), capacity_(n) {
    data_ = allocate(capacity_);
    size_t constructed = 0;
    try {
        for (; constructed < size_; ++constructed) {
            new (data_ + constructed) T(val);
        }
    } catch (...) {
        for (size_t i = 0; i < constructed; ++i) {
            data_[i].~T();
        }
        deallocate(data_);
        throw;
    }
}

template<class T>
Vector<T>::Vector(const Vector& other) : size_(other.size_), capacity_(other.size_) {
    data_ = allocate(capacity_);
    size_t constructed = 0;
    try {
        for (; constructed < size_; ++constructed) {
            new (data_ + constructed) T(other.data_[constructed]);
        }
    } catch (...) {
        for (size_t i = 0; i < constructed; ++i) {
            data_[i].~T();
        }
        deallocate(data_);
        throw;
    }
}

template<class T>
Vector<T>::Vector(Vector&& other) noexcept : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

template<class T>
Vector<T>::Vector(std::initializer_list<T> list) : size_(list.size()), capacity_(list.size()) {
    data_ = allocate(capacity_);
    size_t constructed = 0;
    try {
        for (const auto& item : list) {
            new (data_ + constructed) T(item);
            ++constructed;
        }
    } catch (...) {
        for (size_t i = 0; i < constructed; ++i) {
            data_[i].~T();
        }
        deallocate(data_);
        throw;
    }
}

template<class T>
Vector<T>::~Vector() {
    clear();
    deallocate(data_);
}

template<class T>
Vector<T>& Vector<T>::operator=(const Vector& other) {
    if (this != &other) {
        Vector temp(other);
        this->swap(temp);
    }
    return *this;
}

template<class T>
Vector<T>& Vector<T>::operator=(Vector&& other) noexcept {
    if (this != &other) {
        clear();
        deallocate(data_);
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

template<class T>
void Vector<T>::swap(Vector& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

template<class T>
void Vector<T>::clear() noexcept {
    for (size_t i = 0; i < size_; ++i) {
        data_[i].~T();
    }
    size_ = 0;
}

template<class T>
void Vector<T>::reserve(size_t new_capacity) {
    if (new_capacity <= capacity_) return;

    T* new_data = allocate(new_capacity);
    size_t i = 0;
    try {
        for (; i < size_; ++i) {

            new (new_data + i) T(std::move_if_noexcept(data_[i]));
        }
    } catch (...) {
        for (size_t j = 0; j < i; ++j) {
            new_data[j].~T();
        }
        deallocate(new_data);
        throw;
    }

    clear();
    deallocate(data_);
    data_ = new_data;
    capacity_ = new_capacity;
}

template<class T>
void Vector<T>::push_back(const T& value) {
    if (size_ == capacity_) {
        reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    new (data_ + size_) T(value);
    ++size_;
}

template<class T>
void Vector<T>::push_back(T&& value) {
    if (size_ == capacity_) {
        reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    new (data_ + size_) T(std::move(value));
    ++size_;
}

template<class T>
void Vector<T>::pop_back() noexcept {
    if (size_ > 0) {
        --size_;
        data_[size_].~T();
    }
}

template<class T>
void Vector<T>::resize(size_t new_size) {
    if (new_size > size_) {
        reserve(new_size);
        for (size_t i = size_; i < new_size; ++i) {
            new (data_ + i) T();
        }
    } else {
        for (size_t i = new_size; i < size_; ++i) {
            data_[i].~T();
        }
    }
    size_ = new_size;
}

template<class T>
void Vector<T>::resize(size_t new_size, const T& val) {
    if (new_size > size_) {
        reserve(new_size);
        for (size_t i = size_; i < new_size; ++i) {
            new (data_ + i) T(val);
        }
    } else {
        for (size_t i = new_size; i < size_; ++i) {
            data_[i].~T();
        }
    }
    size_ = new_size;
}

template<class T>
void Vector<T>::shrink_to_fit() {
    if (capacity_ == size_) return;
    if (size_ == 0) {
        deallocate(data_);
        data_ = nullptr;
        capacity_ = 0;
        return;
    }
    T* new_data = allocate(size_);
    for (size_t i = 0; i < size_; ++i) {
        new (new_data + i) T(std::move_if_noexcept(data_[i]));
    }
    clear();
    deallocate(data_);
    data_ = new_data;
    capacity_ = size_;
}


template<class T>
T& Vector<T>::operator[](size_t index) noexcept { return data_[index]; }

template<class T>
const T& Vector<T>::operator[](size_t index) const noexcept { return data_[index]; }

template<class T>
T& Vector<T>::at(size_t index) {
    if (index >= size_) throw std::out_of_range("Index out of range");
    return data_[index];
}

template<class T>
const T& Vector<T>::at(size_t index) const {
    if (index >= size_) throw std::out_of_range("Index out of range");
    return data_[index];
}

template<class T>
T& Vector<T>::front() {
    if (empty()) throw std::logic_error("Vector is empty");
    return data_[0];
}

template<class T>
const T& Vector<T>::front() const {
    if (empty()) throw std::logic_error("Vector is empty");
    return data_[0];
}

template<class T>
T& Vector<T>::back() {
    if (empty()) throw std::logic_error("Vector is empty");
    return data_[size_ - 1];
}

template<class T>
const T& Vector<T>::back() const {
    if (empty()) throw std::logic_error("Vector is empty");
    return data_[size_ - 1];
}


template<class T>
typename Vector<T>::iterator Vector<T>::begin() noexcept { return iterator(data_); }

template<class T>
typename Vector<T>::iterator Vector<T>::end() noexcept { return iterator(data_ + size_); }

template<class T>
typename Vector<T>::const_iterator Vector<T>::begin() const noexcept { return const_iterator(data_); }

template<class T>
typename Vector<T>::const_iterator Vector<T>::end() const noexcept { return const_iterator(data_ + size_); }

template<class T>
typename Vector<T>::const_iterator Vector<T>::cbegin() const noexcept { return const_iterator(data_); }

template<class T>
typename Vector<T>::const_iterator Vector<T>::cend() const noexcept { return const_iterator(data_ + size_); }

template<class T>
size_t Vector<T>::size() const noexcept { return size_; }

template<class T>
size_t Vector<T>::capacity() const noexcept { return capacity_; }

template<class T>
bool Vector<T>::empty() const noexcept { return size_ == 0; }


template<class T>
bool Vector<T>::operator==(const Vector& other) const {
    if (size_ != other.size_) return false;
    for (size_t i = 0; i < size_; ++i) {
        if (data_[i] != other.data_[i]) return false;
    }
    return true;
}

template<class T>
bool Vector<T>::operator!=(const Vector& other) const { return !(*this == other); }

template<class T>
bool Vector<T>::operator<(const Vector& other) const {
    size_t min_size = std::min(size_, other.size_);
    for (size_t i = 0; i < min_size; ++i) {
        if (data_[i] < other.data_[i]) return true;
        if (data_[i] > other.data_[i]) return false;
    }
    return size_ < other.size_;
}

template<class T>
bool Vector<T>::operator>(const Vector& other) const { return other < *this; }

template<class T>
bool Vector<T>::operator>=(const Vector& other) const { return !(*this < other); }

template<class T>
bool Vector<T>::operator<=(const Vector& other) const { return !(*this > other); }


template<class T>
Vector<T>& poplavSort(Vector<T>& obj) {
    if (obj.size() <= 1) return obj;
    bool swapped;
    for (size_t i = 0; i < obj.size() - 1; i++) {
        swapped = false;
        for (size_t j = 0; j < obj.size() - i - 1; j++) {
            if (obj[j] > obj[j + 1]) {
                std::swap(obj[j], obj[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    return obj;
}

template<class T>
Vector<T>& selectionSort(Vector<T>& obj) {
    if (obj.size() <= 1) return obj;
    for (size_t i = 0; i < obj.size() - 1; i++) {
        size_t min_idx = i;
        for (size_t j = i + 1; j < obj.size(); j++) {
            if (obj[j] < obj[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            std::swap(obj[i], obj[min_idx]);
        }
    }
    return obj;
}

#endif