#include <iostream>
#include <stdexcept>
#include "Vector.hpp"

// constructor
template <typename T>
Vector<T>::Vector() : m_size(0), m_capacity(1) {
    m_vec = new T[m_capacity];
}

//destructor
template <typename T>
Vector<T>::~Vector() {
    delete[] m_vec;
}

//copy constructor
template <typename T>
Vector<T>::Vector(const Vector& other) : m_size(other.m_size), m_capacity(other.m_capacity) {
    m_vec = new T[m_capacity];
    for(size_t i = 0; i < m_size; ++i) m_vec[i] = other.m_vec[i];
}

//copy assignment operator
template <typename T>
Vector<T> Vector<T>::operator=(const Vector& other) {
    delete[] m_vec;

    m_size = other.m_size;
    m_capacity = other.m_capacity;
    m_vec = new T[m_capacity];

    for(size_t i = 0; i < m_size; ++i) m_vec[i] = other.m_vec[i];
}

//move constructor
template <typename T>
Vector<T>::Vector( Vector&& other) noexcept : m_vec(other.m_vec), m_size(other.m_size), m_capacity(other.m_capacity) {
    //steal resources
    other.m_vec = nullptr;
    other.m_size = 0;
    other.m_capacity = 0;
}

//move assignment operator
template <typename T>
Vector<T> Vector<T>::operator=(Vector&& other) noexcept {
    //*this might alredy have some shit goin on
    delete[] m_vec;
    
    //steal resources
    m_vec = other.m_vec;
    m_size = other.m_size;
    m_capacity = other.m_capacity;

    other.m_vec = nullptr;
    other.m_size = 0;
    other.m_capacity = 0;

    return *this;
}

template <typename T>
void Vector<T>::resize() {
    if(m_size >= m_capacity) {
        m_capacity <<= 1;
        T* temp_vec = new T[m_capacity];

        for(size_t i = 0; i < m_size; ++i) {
            temp_vec[i] = m_vec[i];
        }

        delete[] m_vec;
        m_vec = temp_vec;
    }
}

template <typename T>
void Vector<T>::push_back(T element) {
    if(m_size == m_capacity) resize();

    m_vec[m_size] = element;
    ++m_size;
}

template <typename T>
T& Vector<T>::pop_back() {
    if(m_size == 0) {
        //do some better error handling here
        return T{};
    }
    --m_size;
    return m_vec[m_size];
}

template <typename T>
void Vector<T>::print() const {

    for (size_t i = 0; i < m_size; i++) {
        std::cout << m_vec[i] << " \n" [i == m_size - 1];
    }

}

template <typename T>
T& Vector<T>::operator[](size_t index) {
    if(index >= m_size - 1 || m_size == 0 || index < 0) {
        throw std::out_of_range("Index out of bounds");
    }
    return m_vec[index];
}

template <typename T>
size_t Vector<T>::get_size() const {
    return m_size;
}

template <typename T>
size_t Vector<T>::get_capacity() const {
    return m_capacity;
}
