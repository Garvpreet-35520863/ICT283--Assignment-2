#ifndef MAP_H
#define MAP_H

#include <map>
using namespace std;

/**
     * @file Map.h
     * @brief Wrapper around std::map providing simplified interface.
     * @author Garvpreet Singh
     * @version 1.0
     * @date 1/05/2026
     */

/**
 * @class Map
 * @brief Wrapper around std::map providing simplified interface.
 *
 * This class encapsulates STL map functionality and provides
 * controlled access for insertion, retrieval, and iteration.
 *
 * @param K Key type
 * @param V Value type
 */
template <class K, class V>
class Map {
private:

    /// Internal STL map container
    map<K, V> m;

public:

    /**
     * @brief Inserts or updates a key-value pair.
     * @param key Key to insert
     * @param value Value associated with key
     */
    void insert(const K& key, const V& value);

    /**
     * @brief Checks whether a key exists in the map.
     * @param key Key to search
     * @return true if key exists, false otherwise
     */
    bool contains(const K& key) const;

    /**
     * @brief Retrieves value associated with a key (const version).
     * @param key Key to search
     * @return Constant reference to value or std::out_of_range if key not found
     */
    const V& get(const K& key) const;

    /**
     * @brief Retrieves value associated with a key (modifiable version).
     * @param key Key to search
     * @return Reference to value or std::out_of_range if key not found
     */
    V& get(const K& key);

    /**
     * @brief Access operator for map values.
     *
     * WARNING: Inserts default value if key does not exist.
     *
     * @param key Key to access
     * @return Reference to value
     */
    V& operator[](const K& key);

    /**
     * @brief Removes a key-value pair from the map.
     * @param key Key to remove
     */
    void remove(const K& key);

    /**
     * @brief Returns number of elements in the map.
     * @return Size of map
     */
    int size() const;

    /**
     * @brief Checks whether the map is empty.
     * @return true if empty, false otherwise
     */
    bool empty() const;

    /**
     * @brief Returns iterator to beginning of map.
     * @return Iterator pointing to first element
     */
    typename map<K, V>::iterator begin();

    /**
     * @brief Returns iterator to end of map.
     * @return Iterator pointing past last element
     */
    typename map<K, V>::iterator end();

    /**
     * @brief Returns const iterator to beginning.
     * @return Const iterator pointing to first element
     */
    typename map<K, V>::const_iterator begin() const;

    /**
     * @brief Returns const iterator to end.
     * @return Const iterator pointing past last element
     */
    typename map<K, V>::const_iterator end() const;
};

template <class K, class V>
void Map<K, V>::insert(const K& key, const V& value) {
    m[key] = value;
}

template <class K, class V>
bool Map<K, V>::contains(const K& key) const {
    return m.find(key) != m.end();
}

template <class K, class V>
const V& Map<K, V>::get(const K& key) const {
    return m.at(key);
}

template <class K, class V>
V& Map<K, V>::get(const K& key) {
    return m.at(key);
}

template <class K, class V>
void Map<K, V>::remove(const K& key) {
    m.erase(key);
}

template <class K, class V>
int Map<K, V>::size() const {
    return m.size();
}

template <class K, class V>
bool Map<K, V>::empty() const {
    return m.empty();
}

template <class K, class V>
V& Map<K, V>::operator[](const K& key) {
    return m[key];
}

template <class K, class V>
typename map<K, V>::iterator Map<K, V>::begin() {
    return m.begin();
}

template <class K, class V>
typename map<K, V>::iterator Map<K, V>::end() {
    return m.end();
}

template <class K, class V>
typename map<K, V>::const_iterator Map<K, V>::begin() const {
    return m.begin();
}

template <class K, class V>
typename map<K, V>::const_iterator Map<K, V>::end() const {
    return m.end();
}

#endif
