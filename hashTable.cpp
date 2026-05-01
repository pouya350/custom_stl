#include "hashTable.h"
#include <vector>
namespace polozhuk {
    template <typename Key, typename T>
    void HashTable<Key, T>::rehash(size_t new_size) {
        auto* new_table = new SinglyOrderedList<HashNode<Key, T>>[new_size];
        for (size_t i = 0; i < size_; i++) {
            auto cur = table_[i].getHead();
            while (cur!=nullptr) {
                const HashNode<Key, T>& newNode = cur->data_;
                size_t index = newNode.hash_ % new_size;
                new_table[index].insert(newNode);
                cur = cur->next_;
            }
        }
        delete[] table_;
        table_ = new_table;
        size_ = new_size;
    }

    template <typename Key, typename T>
    T& HashTable<Key, T>::find(const Key& key) {
        uint64_t h = hashFunction(key);
        size_t index = h % size_;
        HashNode<Key, T> cur(key, T(),h);
        HashNode<Key, T>& realNode = table_[index].find(cur);
        return realNode.kv_.second;

    }
    template <typename Key, typename T>
    bool HashTable<Key, T>::isExist(const Key& key) {
        uint64_t h = hashFunction(key);
        size_t index = h % size_;
        HashNode<Key, T> dummy(key, T(), h);
        try {
            table_[index].find(dummy);
            return true;
        }
        catch (...) {
            return false;
        }
    }

    template <typename Key, typename T>
    void HashTable<Key, T>::insert(const Key& key, const T& value) {
        if (isExist(key)) {
            throw std::out_of_range("Key already exists");
        }
        uint64_t h = hashFunction(key);
        size_t index = h % size_;
        HashNode<Key, T> newNode(key, value, h);
        int old_list_size = table_[index].size();
        try {
            table_[index].insert(newNode);
            if (table_[index].size() > old_list_size) {
                ++number_;
            }
            if (number_ > max_load_factor_ * size_) {
                rehash(2 * size_);
            }
        }
        catch (const std::bad_alloc& e) {
            throw;
        }
        catch (...) {
            throw std::runtime_error("Failed to allocate memory");
        }
    }
    template <typename Key, typename T>
    void HashTable<Key, T>::print() {
        for (size_t i = 0; i < size_; i++) {
            auto cur = table_[i].getHead();
            while (cur!=nullptr) {
                const HashNode<Key, T>& newNode = cur->data_;
                std::cout << newNode.kv_.second << "\n";
                cur = cur->next_;
            }
        }
        std::cout << std::endl;
    }
    template <typename Key, typename T>
    void HashTable<Key, T>::printAndKey() {
        for (size_t i = 0; i < size_; i++) {
            auto cur = table_[i].getHead();
            while (cur!=nullptr) {
                const HashNode<Key, T>& newNode = cur->data_;
                std::cout<< newNode.kv_.first << " -> "<< newNode.kv_.second << "\n";
                cur = cur->next_;
            }
        }
        std::cout << std::endl;
    }

    template <typename Key, typename T>
    void HashTable<Key, T>::remove(const Key& key) {
        if (isExist(key) == false) {
            throw std::out_of_range("Key does not exist");
        }
        uint64_t h = hashFunction(key);
        HashNode<Key, T> deliting(key, T(), h);
        size_t index = deliting.hash_ % size_;
        table_[index].removeKey(deliting);
        --number_;
    }

    template <typename Key, typename T>
    void HashTable<Key, T>::clear() {
        for (size_t i = 0; i < size_; i++) {
            table_[i].clear();
        }
        number_ = 0;
    }

    template <typename Key, typename T>
    T& at(const Key & key)
    {
        auto result = find(key);
        if (result == nullptr)
        {
            throw std::out_of_range("There are not value with specific key");
        }
        return (*result).second;
    }
    template<typename Key, typename T>
    bool HashTable<Key, T>::operator<(const HashTable &other) const {
        if (number_ < other.number_) return true;
        if (number_ > other.number_) return false;
        if (size_ < other.size_) return true;
        if (size_ > other.size_) return false;
        for (size_t i = 0; i < size_; i++) {
            auto cur1 = table_[i].getHead();
            auto cur2 = other.table_[i].getHead();
            while (cur1!=nullptr && cur2!=nullptr) {
                const HashNode<Key, T>& newNode1 = cur1->data_;
                const HashNode<Key, T>& newNode2 = cur2->data_;
                if (newNode1.kv_.first < newNode2.kv_.first) {
                    return true;
                }
                if (newNode1.kv_.first > newNode2.kv_.first) {
                    return false;
                }
                if (newNode1.kv_.second < newNode2.kv_.second) return true;
                if (newNode1.kv_.second > newNode2.kv_.second) return false;
                cur1 = cur1->next_;
                cur2 = cur2->next_;
            }
            if (cur1 == nullptr && cur2 != nullptr) return true;
            if (cur1 != nullptr && cur2 == nullptr) return false;
        }
        return false;
    }
    template<typename Key, typename T>
    bool HashTable<Key, T>::operator==(const HashTable &other) const {
        return !(*this < other || *this > other);
    }
    template<typename Key, typename T>
    bool HashTable<Key, T>::operator!=(const HashTable &other) const {
        return !(*this == other);
    }

    template <typename Key, typename T>
    bool HashTable<Key, T>::operator>(const HashTable &other) const {
        return !(*this < other);
    }
    template <typename Key, typename T>
    size_t HashTable<Key, T>::size() const {
        return size_;
    }
    template <typename Key, typename T>
    size_t HashTable<Key, T>::number() const {
        return number_;
    }
    template class HashTable<std::string, int>;
    template class HashTable<std::string, double>;
    template class HashTable<std::string, float>;
    template class HashTable<std::string, bool>;
    template class HashTable<std::string, char>;
    template class HashTable<std::string, long long>;
    template class HashTable<std::string, unsigned int>;
    template class HashTable<std::string, std::string>;
    template class HashTable<int, int>;
    template class HashTable<int, double>;
    template class HashTable<int, std::string>;
    template class HashTable<int, bool>;
    template class HashTable<long long, std::string>;
    template class HashTable<char, int>;


}


