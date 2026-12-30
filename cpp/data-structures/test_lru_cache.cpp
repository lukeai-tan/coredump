#include "lru_cache.hpp"

#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

void check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void test_missing_and_inserted_keys() {
    LRUCache<int, int> cache(2);
    check(!cache.get(1), "empty cache returns no value");
    cache.put(1, -1);
    check(cache.get(1) == -1, "minus one is a valid stored value");
    check(!cache.get(2), "missing key returns no value");
}

void test_eviction_order() {
    LRUCache<int, int> cache(2);
    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);
    check(!cache.get(1), "insertion evicts oldest entry");
    check(cache.get(2) == 20, "second entry survives eviction");
    check(cache.get(3) == 30, "new entry survives eviction");
}

void test_get_refreshes_recency() {
    LRUCache<int, int> cache(2);
    cache.put(1, 10);
    cache.put(2, 20);
    check(cache.get(1) == 10, "get returns existing value");
    cache.put(3, 30);
    check(!cache.get(2), "get protects accessed entry from eviction");
    check(cache.get(1) == 10, "accessed entry survives");
}

void test_update_refreshes_recency() {
    LRUCache<int, int> cache(2);
    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(1, 100);
    cache.put(3, 30);
    check(!cache.get(2), "update refreshes recency without consuming capacity");
    check(cache.get(1) == 100, "update replaces value");
    check(cache.get(3) == 30, "insertion after update succeeds");
}

void test_capacity_one_and_reinsertion() {
    LRUCache<int, int> cache(1);
    cache.put(1, 10);
    cache.put(1, 11);
    check(cache.get(1) == 11, "update works at capacity one");
    cache.put(2, 20);
    check(!cache.get(1), "capacity one evicts previous key");
    check(cache.get(2) == 20, "capacity one retains new key");
    cache.put(1, 12);
    check(!cache.get(2), "reinserting evicted key evicts current key");
    check(cache.get(1) == 12, "evicted key can be reinserted");
}

void test_invalid_capacity() {
    for (int capacity : {0, -1, std::numeric_limits<int>::min()}) {
        bool threw = false;
        try {
            LRUCache<int, int> cache(capacity);
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        check(threw, "nonpositive capacity throws invalid_argument");
    }
}

void test_string_keys_and_values() {
    LRUCache<std::string, std::string> cache(2);
    cache.put("Alice", "");
    cache.put("Bob", "second");
    check(cache.get("Alice") == "", "empty string is a valid stored value");
    cache.put("Charlie", "third");
    check(!cache.get("Bob"), "eviction works with string keys");
    check(cache.get("Charlie") == "third", "string values are returned");
}

int main() {
    test_missing_and_inserted_keys();
    test_eviction_order();
    test_get_refreshes_recency();
    test_update_refreshes_recency();
    test_capacity_one_and_reinsertion();
    test_invalid_capacity();
    test_string_keys_and_values();
    std::cout << "All LRU cache tests passed!\n";
}
