#include <list>
#include <unordered_map>
#include <optional>
#include <stdexcept>
#include <cstddef>
#include <cassert>
#include <iostream>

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
        if(cap == 0){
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

int main() {
    LRUCache<int, int> cache(3);

    cache.put(1, 1);
    cache.put(2, 1);
    cache.put(3, 1);

    assert(cache.get(1) == 1);

    cache.put(4, 1);

    assert(!cache.get(2).has_value());

    LRUCache<std::string, int> scores(2);

    scores.put("Alice", 100);
    scores.put("Bob", 200);

    assert(scores.get("Alice") == 100);

    scores.put("Charlie", 300);

    assert(!scores.get("Bob").has_value());

    LRUCache<int, std::string> names(2);

    names.put(1, "Alice");
    names.put(2, "Bob");

    assert(names.get(1) == "Alice");

    std::cout << "All assertions passed!\n";
}
