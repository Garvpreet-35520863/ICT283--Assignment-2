#ifndef MAP_H
#define MAP_H

#include <map>
using namespace std;

template <class K, class V>
class Map {
private:
    map<K, V> m;  // encapsulated STL map

public:
    // Insert or update
    void insert(const K& key, const V& value);

    // Check if key exists
    bool contains(const K& key) const;

    // Access value
    V& get(const K& key);

    // Another way to access
    V& operator[](const K& key);

    // Remove key
    void remove(const K& key);

    // Size
    int size() const;

    // Check empty
    bool empty() const;
};

// Insert
template <class K, class V>
void Map<K, V>::insert(const K& key, const V& value) {
    m[key] = value;
}

// Contains
template <class K, class V>
bool Map<K, V>::contains(const K& key) const {
    return m.find(key) != m.end();
}

// Get value
template <class K, class V>
V& Map<K, V>::get(const K& key) {
    return m[key];  // creates if not exist
}

// Remove
template <class K, class V>
void Map<K, V>::remove(const K& key) {
    m.erase(key);
}

// Size
template <class K, class V>
int Map<K, V>::size() const {
    return m.size();
}

// Empty
template <class K, class V>
bool Map<K, V>::empty() const {
    return m.empty();
}
template <class K, class V>
V& Map<K, V>::operator[](const K& key) {
    return m[key];
}

#endif
