#ifndef DATASTORAGE_H
#define DATASTORAGE_H

#include <iostream>
using namespace std;

    /**
     * @file Bst.h
     * @brief Static utility container used to temporarily store data during BST traversals.
     *
     * @author Garvpreet Singh
     * @version 1.0
     * @date 1/05/2026
     */

    /**
     * @class DataStorage
     * @brief Static utility container used to temporarily store data during BST traversals.
     *
     * This class acts as a global buffer using a static Vector to collect values
     * during in-order / pre-order / post-order traversal operations.
     *
     * It is primarily used as a callback storage mechanism for BST traversal.
     *
     * @param T Type of elements stored in the container.
     */
template <class T>
class DataStorage
{
public:

    /**
     * @brief Callback function used during BST traversal.
     *
     * Adds a value into the internal static storage.
     *
     * @param value Element to store.
     */
    static void collect(const T& value);

    /**
     * @brief Resets the storage by clearing all stored elements.
     */
    static void reset();

    /**
     * @brief Returns number of elements currently stored.
     * @return Number of stored elements.
     */
    static int size();

    /**
     * @brief Retrieves an element at a given index.
     * @param index Position of element.
     * @return Reference to stored element.
     */
    static T& get(int index);

private:

    /// Static vector used as shared storage across all calls
    static Vector<T> data;
};

template <class T>
Vector<T> DataStorage<T>::data;


template <class T>
void DataStorage<T>::collect(const T& value)
{
    data.add(value);
}

template <class T>
void DataStorage<T>::reset()
{
    data.reset();
}

template <class T>
int DataStorage<T>::size()
{
    return data.get_size();
}

template <class T>
T& DataStorage<T>::get(int index)
{
    return data[index];
}

#endif // DATASTORAGE_H
