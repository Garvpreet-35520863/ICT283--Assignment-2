#ifndef NODE_H
#define NODE_H

template <class T>
class Bst;

    /**
     * @file node.h
     * @brief Node class to store pointer value and links.
     *
     * This template class provides a method to store value of pointer and
     * points to left/right link
     * @param T Data type stored in the vector
     *
     * @author Garvpreet Singh
     * @version 1.0
     * @date 1/04/2026
     */

    /**
     * @class Node
     * @brief Represents a single node in a Binary Search Tree (BST).
     *
     * Each node stores a value and pointers to its left and right children.
     * This class is used internally by the Bst class and is not intended
     * for direct external use.
     *
     * @param T Type of data stored in the node.
     */
template <class T>
class Node {
private:

    /// Data stored in the node
    T data;

    /// Pointer to left child node
    Node<T>* left;

    /// Pointer to right child node
    Node<T>* right;

    /// BST class is allowed to access private members
    friend class Bst<T> ;

    /**
     * @brief Constructs a node with a given value.
     * @param value Value to store in the node.
     */
    Node(const T& value)
        : data(value), left(nullptr), right(nullptr) {}

};

#endif // NODE_H
