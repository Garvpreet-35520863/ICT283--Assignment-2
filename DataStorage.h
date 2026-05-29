#ifndef DATASTORAGE_H
#define DATASTORAGE_H

#include <iostream>
using namespace std;

template <class T>
class DataStorage
{
public:

    // callback function for BST traversal
    static void collect(T& value);

    // reset storage before reuse
    static void reset();

    // number of stored items
    static int size();

    // access stored element
    static T& get(int index);

private:
    static Vector<T> data;
};

template <class T>
Vector<T> DataStorage<T>::data;

template <class T>
void DataStorage<T>::collect(T& value)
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
