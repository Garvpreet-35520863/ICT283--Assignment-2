#ifndef NODE_H
#define NODE_H

template <class T>
class Bst;

template <class T>
class Node {
private:
    T data;
    Node<T>* left;
    Node<T>* right;
    friend class Bst<T> ;
    Node(const T& value) : data(value), left(nullptr), right(nullptr) {}

};

#endif // NODE_H
