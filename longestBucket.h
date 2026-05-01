#ifndef HASH_LONGESTBUCKET_HPP
#define HASH_LONGESTBUCKET_HPP
#include "hashTable.h"
#include "common/HashList.h"
template <typename Key, typename T>
size_t longestBucket(const polozhuk::HashTable<Key, T>& table) {
    if (table.size() == 0) return 0;
    if (table.number() == 0) return 0;
    int result = 0;
    for (size_t i = 0; i < table.size(); i++) {
        int count = 0;
        auto cur = table.getBucket(i).getHead();
        while (cur!=nullptr) {
            ++count;
            cur = cur->next_;
        }
        if (count > result) result = count;
    }
    return result;
}
#endif