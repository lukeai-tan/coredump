#include <list>
#include <unordered_map>
#include <cassert>
#include <iostream>

template<typename Key, typename Value>
struct CustomPair {
    Key key;
    Value value;

    CustomPair(const Key& k, const Value& v): key(k), value(v) {};
};

class LRUCache {
private:
    using Entry = CustomPair<int, int>;
    using ListIt = std::list<Entry>::iterator;

    size_t capacity;
    std::list<Entry> items;
    std::unordered_map<int, ListIt> cache;

public:
    explicit LRUCache(int cap): capacity(cap) {}
    
    int get(int key) {
        auto it = cache.find(key);
        if(it == cache.end()) {
            return -1;
        }
        items.splice(items.begin(), items, it->second);
        return it->second->value;
    }

    void put(int key, int value) {
        auto it = cache.find(key);
        if(it != cache.end()){
            it->second->value = value;
            items.splice(items.begin(), items, it->second);
            return;
        }

        if(items.size() == capacity){
            int lru_key = items.back().key;
            items.pop_back();
            cache.erase(lru_key);
        }

        items.emplace_front(key, value);
        cache[key] = items.begin();
    }
};

int main() {
    int n = 3;
    LRUCache lru(n);
    lru.put(1, 1);
    lru.put(2, 1);
    lru.put(3, 1);
    assert(lru.get(1) == 1);
    lru.put(4, 1);
    assert(lru.get(2) == -1);

    std::cout << "All assertions passed!" << std::endl;
    return 0;
}
