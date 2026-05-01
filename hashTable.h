#ifndef HASH_HASHTABLE_H
#define HASH_HASHTABLE_H
#include <string>
#include "common/HashList.h"
#include "hashNode.h"
#include <sstream>
namespace polozhuk {
    template <typename Key, typename T>
    class HashTable {
    public:
        HashTable();
        HashTable(size_t size): size_(size), table_(new SinglyOrderedList<HashNode<Key,T>>[size_]),
        number_(0){};
        ~HashTable() {
            delete[] table_;
        }
        HashTable(const HashTable& other) = delete;
        HashTable& operator=(const HashTable& other) = delete;
        HashTable(HashTable&& other) = delete;
        HashTable& operator=(HashTable&& other) = delete;
        T& find(const Key& key);
        bool isExist(const Key& key);
        void insert(const Key& key, const T& value);
        void remove(const Key& key);
        void print();
        void printAndKey();
        void clear();
        T& at(const Key& key);
        size_t size() const;
        size_t number() const;

        bool operator==(const HashTable& other) const;
        bool operator!=(const HashTable& other) const;
        bool operator<(const HashTable& other) const;
        bool operator>(const HashTable& other) const;
        const SinglyOrderedList<HashNode<Key, T>>& getBucket(size_t index) const {
            if (index >= size_) {
                throw std::out_of_range("No any buckets");
            }
            return table_[index];
        }
        friend std::ostream& operator<<(std::ostream& os, const HashTable& ht) {
            for (size_t i = 0; i < ht.size_; i++) {
                auto cur = ht.table_[i].getHead();
                if (cur != nullptr) {
                    os << i<< " ";
                }
                while (cur != nullptr) {
                    os << cur->data_.kv_.second << " ";
                    cur = cur->next_;
                }
                if (ht.table_[i].getHead() != nullptr) {
                    os << "\n";
                }
            }
            return os;
        }
    private:
        size_t size_;
        SinglyOrderedList<HashNode<Key, T>>* table_;
        size_t number_;
        double max_load_factor_ = 0.7;
        uint64_t hashFunction(const Key& key) const {
            std::stringstream ss;
            ss << key;
            std::string strKey = ss.str();
            uint64_t hash = 5381;
            for (char c : strKey) {
                hash = (hash * 33) + static_cast<uint64_t>(c);
            }
            return hash;
        }
        void rehash(size_t newsize);
    };

}

#endif