#pragma once

#include <list>
#include <unordered_map>
#include <optional>
#include <stdexcept>
#include <cstddef>

template<typename Key, typename Value>
class LRUCache {
private:
    struct Entry {
        Key key;
        Value value;
    };
    
    using List = std::list<Entry>;
    using ListIt = typename List::iterator;

    size_t capacity;
    List items;
    std::unordered_map<Key, ListIt> cache;

public:
    explicit LRUCache(int cap): capacity(cap) {
        if(cap <= 0){
            throw std::invalid_argument("Capacity must be positive");
        }
    }
    
    std::optional<Value> get(const Key& key){
        auto it = cache.find(key);
        if(it == cache.end()) {
            return std::nullopt;
        }
        items.splice(items.begin(), items, it->second);
        return it->second->value;
    }

    void put(const Key& key, const Value& value) {
        auto it = cache.find(key);
        if(it != cache.end()){
            it->second->value = value;
            items.splice(items.begin(), items, it->second);
            return;
        }

        if(items.size() == capacity){
            Key lru_key = items.back().key;
            items.pop_back();
            cache.erase(lru_key);
        }

        items.emplace_front(Entry{key, value});
        cache[key] = items.begin();
    }
};

