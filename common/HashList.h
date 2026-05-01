#ifndef LIST_LIST_H
#define LIST_LIST_H
#include <iostream>
#include <string>
namespace polozhuk{
    template <typename T>
    class SinglyOrderedList {
        struct Node {
            T data_;
            Node* next_;
            Node(const T& item, Node* next = nullptr): data_(item), next_(next) {}
        };
        Node* head_;
        Node* tail_;
        int size_;
        void swap(SinglyOrderedList& other) noexcept;
        bool isSorted() const;
    public:
        class Iterator {
    private:
        Node* current;

    public:

            using iterator_category = std::forward_iterator_tag;
            using value_type        = T;
            using difference_type   = std::ptrdiff_t;
            using pointer           = T*;
            using reference         = T&;

            explicit Iterator(Node* ptr) : current(ptr) {}

            reference operator*() const { return current->data_; }
            pointer operator->() { return &(current->data_); }


            Iterator& operator++() {
                if (current) {
                    current = current->next_;
                }
                return *this;
            }

            Iterator operator++(int) {
                Iterator tmp = *this;
                ++(*this);
                return tmp;
            }
            bool operator==(const Iterator& other) const { return current == other.current; }
            bool operator!=(const Iterator& other) const { return current != other.current; }
        };
        class ConstIterator {
        private:
            const Node* current;

        public:
            using iterator_category = std::forward_iterator_tag;
            using value_type        = const T;
            using difference_type   = std::ptrdiff_t;
            using pointer           = const T*;
            using reference         = const T&;
            explicit ConstIterator(const Node* ptr) : current(ptr) {}
            reference operator*() const { return current->data_; }
            pointer operator->() const { return &(current->data_); }
            ConstIterator& operator++() {
                if (current) {
                    current = current->next_;
                }
                return *this;
            }

            ConstIterator operator++(int) {
                ConstIterator tmp = *this;
                ++(*this);
                return tmp;
            }

            bool operator==(const ConstIterator& other) const { return current == other.current; }
            bool operator!=(const ConstIterator& other) const { return current != other.current; }
        };
        Iterator begin() { return Iterator(head_); }
        Iterator end()   { return Iterator(nullptr); }

        ConstIterator begin() const { return ConstIterator(head_); }
        ConstIterator end() const   { return ConstIterator(nullptr); }

        ConstIterator cbegin() const { return ConstIterator(head_); }
        ConstIterator cend() const   { return ConstIterator(nullptr); }
        SinglyOrderedList();
        SinglyOrderedList(const T& value);
        SinglyOrderedList(const SinglyOrderedList<T>& other);
        SinglyOrderedList(SinglyOrderedList&& other) noexcept;
        ~SinglyOrderedList();
        SinglyOrderedList& operator=(const SinglyOrderedList& other);
        SinglyOrderedList& operator=(SinglyOrderedList&& other) noexcept;
        bool operator==(const SinglyOrderedList& other);
        T& head();
        T& tail();
        const T& head() const;
        const T& tail() const;
        bool search(const T& value) const;
        void insert(const T& value);
        void insert(T&& value);
        T& find(const T& value);
        void removeHead();
        void removeKey(const T& value);
        void clear();
        int size() const;
        bool isEmpty() const;
        Node* getHead();
        Node* getTail();
        const Node* getHead() const;
        const Node* getTail() const;
        void print() const;
        Node* findLowKey(const T& key);
        friend std::ostream& operator<<(std::ostream& os, const SinglyOrderedList<T>& list) {
            auto iter = list.getHead();
            while (iter != nullptr) {

                os << iter->data_ << " ";
                iter = iter->next_;
            }
            return os;
        }
    };
};

#endif
