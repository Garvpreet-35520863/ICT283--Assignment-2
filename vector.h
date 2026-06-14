#ifndef VECTOR_H
#define VECTOR_H

    /**
     * @file Vector.h
     * @brief Custom dynamic array (vector) implementation.
     *
     * This template class provides a simplified version of std::vector,
     * supporting dynamic memory allocation, resizing, element access,
     * and deep copying.
     *
     * It is used throughout the system to store weather records and
     * computed statistical results.
     *
     * @param T Data type stored in the vector
     *
     * @author Garvpreet Singh
     * @version 1.0
     * @date 1/04/2026
     */

    /**
     * @class Vector
     * @brief A simple dynamically resizing array implementation.
     *
     * This class provides functionality similar to std::vector including:
     * dynamic resizing, element access, deep copy semantics, and manual memory management.
     *
     * Implemented using raw pointers for educational purposes.
     */
template <class T>
class Vector
{
public:

        /**
         * @brief Default constructor
         *
         * Initializes vector with default capacity (2).
         */
    Vector();

        /**
         * @brief Parameterized constructor
         * @param n Initial capacity of the vector
         */
    explicit Vector(int n);

        /**
         * @brief Copy constructor
         * @param other Vector to copy from
         */
    Vector(const Vector& other);

        /**
         * @brief Assignment operator
         * @param other Vector to assign from
         * @return Reference to current object
         */
    Vector& operator=(const Vector& other);
        /**
         * @brief Const element access operator
         * @param index Position in vector
         * @return Constant reference to element
         */
    const T& operator[](int index) const;

        /**
         * @brief Non-const element access operator
         * @param index Position in vector
         * @return Reference to element
         */
    T& operator[](int index);

        /**
         * @brief Returns number of elements in vector
         * @return Current size
         */
    int get_size() const;

        /**
         * @brief Adds a new element to the vector
         * @param val Value to insert
         */
    void add(const T& val);

        /**
         * @brief Destructor
         *
         * Frees dynamically allocated memory.
         */
    ~Vector();

    void reset();

private:

        /// Pointer to dynamically allocated array
    T* data;

        /// Current capacity of the array
    int capacity;

        /// Number of elements currently stored
    int size;

        /**
         * @brief Doubles the capacity of the vector
         *
         * Used internally when capacity is exceeded.
         */
    void increment_size();

        /**
         * @brief Copies data from another vector
         * @param other Source vector
         */
    void copy(const Vector& other);

};

template <class T>
Vector<T>::Vector()
    : data(new T[2]), capacity(2), size(0)
{}

template <class T>
Vector<T>::Vector(int n)
{   if(n<0){
    capacity = 2;
    size = 0;
    data = new T[capacity];
}
    else{
        capacity = n;
        size = 0;
        data = new T[capacity];}
}

template <class T>
Vector<T>::~Vector()
{
    delete[] data;
    data = nullptr;
}

template <class T>
void Vector<T>::reset() {
    delete[] data;
    capacity = 2;
    size = 0;
    data = new T[capacity];
}

template <class T>
Vector<T>::Vector(const Vector& other)
{
    data = nullptr;
    copy(other);
}

template <class T>
Vector<T>& Vector<T>::operator=(const Vector& other)
{
    if (this != &other)
    {
        delete[] data;
        copy(other);
    }
    return *this;
}

template <class T>
void Vector<T>::copy(const Vector& other){

    capacity = other.capacity;
    size = other.size;

    data = new T[capacity];

    for (int i = 0; i < size; i++)
    {
        data[i] = other.data[i];
    }
}

template <class T>
const T& Vector<T>::operator[](int index) const
{
    return data[index]; // assume valid index (as per assignment spec)
}

template <class T>
T& Vector<T>::operator[](int index)
{
    return data[index];
}

template <class T>
int Vector<T>::get_size() const
{
    return size;
}

template <class T>
void Vector<T>::add(const T& value)
{
    if (size == capacity)
    {
        increment_size();
    }

    data[size++] = value;
}

template <class T>
void Vector<T>::increment_size()
{
    capacity = capacity * 2;

    T* newData = new T[capacity];

    for (int i = 0; i < size; i++)
    {
        newData[i] = data[i];
    }

    delete[] data;
    data = newData;
}

#endif // VECTOR_H
