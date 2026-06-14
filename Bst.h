#ifndef BST_H
#define BST_H

#include "node.h"

using namespace std;

    /**
     * @file Bst.h
     * @brief Custom Binary search tree implementation.
     *
     * This template class provides a simplified version of std::tree,
     * supporting insertion, deletion, traversal, searching,
     * deep copy, and validation of BST properties.
     * @param T Data type stored in the node
     *
     * @author Garvpreet Singh
     * @version 1.0
     * @date 1/05/2026
     */

/**
 * @class Bst
 * @brief Generic Binary Search Tree (BST) implementation.
 *
 * Provides insertion, deletion, traversal, searching,
 * deep copy, and validation of BST properties.
 *
 * @param T Data type stored in the tree nodes.
 */
template <class T>
class Bst
{
public:

    /// Function pointer type used for traversal callbacks
    typedef void (*f1Typ)(const T&);

    /**
     * @brief Constructs an empty BST.
     */
    Bst();

    /**
     * @brief Copy constructor (deep copy).
     * @param other BST to copy from.
     */
    Bst(const Bst& other);

    /**
     * @brief Assignment operator (deep copy).
     * @param other BST to assign from.
     * @return Reference to this BST.
     */
    Bst& operator=(const Bst& other);

    /**
     * @brief Inserts a value into the BST.
     * @param value Value to insert.
     */
    void insert(const T& value);

    /**
     * @brief Deletes all nodes in the BST.
     */
    void Delete();

    /**
     * @brief Performs in-order traversal (sorted output).
     * @param visit Function to process each node's data.
     */
    void inOrder(f1Typ visit) const;

    /**
     * @brief Performs pre-order traversal.
     * @param visit Function to process each node's data.
     */
    void preOrder(f1Typ visit) const;

    /**
     * @brief Performs post-order traversal.
     * @param visit Function to process each node's data.
     */
    void postOrder(f1Typ visit) const;

    /**
     * @brief Searches for a value in the BST.
     * @param value Value to search for.
     * @return true if found, false otherwise.
     */
    bool search(const T& value) const;

    /**
     * @brief Checks if the tree satisfies BST properties.
     * @return true if valid BST, false otherwise.
     */
    bool isBST() const;

    /**
     * @brief Destructor.
     */
    ~Bst();

private:

    /// Root node of the BST
    Node<T>* root;

    /**
     * @brief Creates a deep copy of a subtree.
     * @param node Root of subtree to copy.
     * @return Pointer to copied subtree.
     */
    Node<T>* copy_tree(const Node<T>* node);

    /**
     * @brief Inserts a value into a subtree.
     * @param node Current subtree root.
     * @param value Value to insert.
     * @return Updated subtree root.
     */
    Node<T>* insert_tree(Node<T>* node, const T& value);

    /**
     * @brief Recursively deletes a subtree.
     * @param node Reference to subtree root.
     */
    void Delete_tree(Node<T>* &node);

    /**
     * @brief In-order traversal of subtree.
     * @param node Current node.
     * @param visit Callback function.
     */
    void inOrder_tree(const Node<T>* node, f1Typ visit) const;

    /**
     * @brief Pre-order traversal of subtree.
     * @param node Current node.
     * @param visit Callback function.
     */
    void preOrder_tree(const Node<T>* node, f1Typ visit) const;

    /**
     * @brief Post-order traversal of subtree.
     * @param node Current node.
     * @param visit Callback function.
     */
    void postOrder_tree(const Node<T>* node, f1Typ visit) const;

    /**
     * @brief Searches a subtree for a value.
     * @param node Current node.
     * @param value Value to search for.
     * @return true if found, false otherwise.
     */
    bool search_tree(const Node<T>* node, const T& value) const;

    /**
     * @brief Validates BST property using in-order traversal logic.
     * @param node Current node.
     * @param prev Previously visited value.
     * @param first Tracks first visit.
     * @return true if valid BST.
     */
    bool isBST_tree(const Node<T>* node, T& prev, bool& first) const;
};

// Implementation

template <class T>
Bst<T>::Bst() : root(nullptr) {}

template <class T>
Node<T>* Bst<T>::copy_tree(const Node<T>* node)
{
    if (!node) return nullptr;

    Node<T>* newNode = new Node<T>(node->data);
    newNode->left = copy_tree(node->left);
    newNode->right = copy_tree(node->right);

    return newNode;
}

template <class T>
Bst<T>::Bst(const Bst<T>& other)
{
    root = copy_tree(other.root);
}

template <class T>
Bst<T>& Bst<T>::operator=(const Bst<T>& other)
{
    if (this != &other)
    {
        Delete();
        root = copy_tree(other.root);
    }
    return *this;
}

template <class T>
void Bst<T>::insert(const T& value)
{
    root = insert_tree(root, value);
}

template <class T>
Node<T>* Bst<T>::insert_tree(Node<T>* node, const T& value)
{
    if (node == nullptr)
        return new Node<T>(value);

    if (value < node->data)
        node->left = insert_tree(node->left, value);
    else if (value > node->data)
        node->right = insert_tree(node->right, value);

    return node;
}

template <class T>
void Bst<T>::Delete()
{
    Delete_tree(root);
    root = nullptr;
}

template <class T>
void Bst<T>::Delete_tree(Node<T>* &node)
{
    if (!node) return;

    Delete_tree(node->left);
    Delete_tree(node->right);

    delete node;
    node = nullptr;
}

template <class T>
void Bst<T>::inOrder(f1Typ visit) const
{
    inOrder_tree(root, visit);
}

template <class T>
void Bst<T>::inOrder_tree(const Node<T>* node, f1Typ visit) const
{
    if (!node) return;

    inOrder_tree(node->left, visit);
    visit(node->data);
    inOrder_tree(node->right, visit);
}

template <class T>
void Bst<T>::preOrder(f1Typ visit) const
{
    preOrder_tree(root, visit);
}

template <class T>
void Bst<T>::preOrder_tree(const Node<T>* node, f1Typ visit) const
{
    if (!node) return;

    visit(node->data);
    preOrder_tree(node->left, visit);
    preOrder_tree(node->right, visit);
}

template <class T>
void Bst<T>::postOrder(f1Typ visit) const
{
    postOrder_tree(root, visit);
}

template <class T>
void Bst<T>::postOrder_tree(const Node<T>* node, f1Typ visit) const
{
    if (!node) return;

    postOrder_tree(node->left, visit);
    postOrder_tree(node->right, visit);
    visit(node->data);
}

template <class T>
bool Bst<T>::search(const T& value) const
{
    return search_tree(root, value);
}

template <class T>
bool Bst<T>::search_tree(const Node<T>* node, const T& value) const
{
    if (!node) return false;

    if (node->data == value)
        return true;

    if (value < node->data)
        return search_tree(node->left, value);

    return search_tree(node->right, value);
}

template <class T>
bool Bst<T>::isBST() const
{
    T prev{};
    bool first = true;
    return isBST_tree(root, prev, first);
}

template <class T>
bool Bst<T>::isBST_tree(const Node<T>* node, T& prev, bool& first) const
{
    if (!node) return true;

    if (!isBST_tree(node->left, prev, first))
        return false;

    if (!first && node->data < prev)
        return false;

    prev = node->data;
    first = false;

    return isBST_tree(node->right, prev, first);
}

template <class T>
Bst<T>::~Bst()
{
    Delete();
}

#endif // BST_H
