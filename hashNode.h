#ifndef HASH_HASHNODE_HPP
#define HASH_HASHNODE_HPP
#include <utility>
#include <cstdint>
#include <iostream>
namespace polozhuk {
    template<typename Key, typename T>
    struct HashNode {
        std::pair<const Key, T> kv_;
        uint64_t hash_ = 0;
        HashNode(const Key& k, const T& v, uint64_t h) : kv_(k, v), hash_(h) {}
        HashNode(const Key& k) : kv_(k, T()), hash_(0) {}
        HashNode() : kv_(Key(), T()), hash_(0) {}
    };
    template <typename Key, typename T>
    bool operator==(const HashNode<Key, T>& lhs, const HashNode<Key, T>& rhs) {
        return lhs.kv_.first == rhs.kv_.first;
    }
    template <typename Key, typename T>
    bool operator!=(const HashNode<Key, T>& lhs, const HashNode<Key, T>& rhs) {
        return !(lhs == rhs);
    }
    template <typename Key, typename T>
    bool operator<(const HashNode<Key, T>& lhs, const HashNode<Key, T>& rhs) {
        return lhs.kv_.first < rhs.kv_.first;
    }
    template <typename Key, typename T>
    bool operator>=(const HashNode<Key, T>& lhs, const HashNode<Key, T>& rhs) {
        return !(lhs < rhs);
    }
    template <typename Key, typename T>
    bool operator>(const HashNode<Key, T>& lhs, const HashNode<Key, T>& rhs) {
        return rhs < lhs;
    }

    template <typename Key, typename T>
    bool operator<=(const HashNode<Key, T>& lhs, const HashNode<Key, T>& rhs) {
        return !(rhs < lhs);

    }
    template <typename Key, typename T>
    std::ostream& operator<<(std::ostream& os, const HashNode<Key, T>& ht) {
        os << ht.kv_.first;
        os << " " << ht.kv_.second;
        return os;
    }

}

#endif