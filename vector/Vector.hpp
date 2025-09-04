#pragma once
#include <stddef.h>

template <typename T> 
class Vector {

private :
    T* m_vec;
    size_t m_size;
    size_t m_capacity;

    void resize();

public:
    Vector();
    ~Vector();

    Vector(const Vector& vector);//copy constructor
    Vector operator=(const Vector& other);//copy assignment operator

    Vector(Vector&& other) noexcept;//move constructor
    Vector operator=(Vector&& other) noexcept;//move assignment operator
    
    T& operator[](size_t index) ;
  
    void push_back(T element);
    T& pop_back();

    size_t get_size() const;
    size_t get_capacity() const;

    void print() const;
};
