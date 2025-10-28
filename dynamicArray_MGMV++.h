#include <iostream>
#include <stdexcept> // for std::out_of_range
using namespace std;

template <typename T>
class DynamicArray
{
private:
    T *data;
    unsigned int size;
    unsigned int capacity;
    // ------------------------------------------
    void arrayExpanding()
    {
        capacity *= 2;
        T *temp = new T[capacity];
        for (unsigned int i = 0; i < size; i++)
            temp[i] = data[i];
        delete[] data;
        data = temp;
    }
    // ------------------------------------------
    void arrayShrinking()
    {
        if (capacity <= 1)
            return; // Prevent shrinking below initial capacity
        capacity = size;
        T *temp = new T[capacity];
        for (unsigned int i = 0; i < size; i++)
            temp[i] = data[i];
        delete[] data;
        data = temp;
    }
    // ------------------------------------------
    void push(const T &value)
    {
        if (size == capacity)
            arrayExpanding();
        data[size++] = value;
    }
    // ------------------------------------------
    void pop()
    {
        if (size == 0)
            return;         // Prevent popping from an empty array
        data[--size] = T(); // Reset to default value of type T
        if (size <= capacity / 2)
            arrayShrinking();
    }
    // ------------------------------------------
    T &atIndex(unsigned int index)
    {
        if (index >= size)
            throw out_of_range("Index out of range");
        return data[index];
    }
    // ------------------------------------------
    void insertElementAt(unsigned int index, const T &value)
    {
        if (index > size)
            throw out_of_range("Index out of range");
        if (size == capacity)
            arrayExpanding();
        for (unsigned int i = size; i > index; i--)
            data[i] = data[i - 1];
        data[index] = value;
        size++;
    }
    // ------------------------------------------
    void deleteElementAt(unsigned int index)
    {
        if (index >= size)
            throw out_of_range("Index out of range");
        for (unsigned int i = index; i < size - 1; i++)
            data[i] = data[i + 1];
        data[--size] = T(); // Reset to default value of type T
        if (size <= capacity / 2)
            arrayShrinking();
    }
    // ------------------------------------------
    void printArray() const
    {
        for (unsigned int i = 0; i < size; i++)
            cout << data[i] << " ";
        cout << endl;
    }
    // ------------------------------------------

public:
    // ------------------------------------------
    DynamicArray() : size(0), capacity(1), data(new T[capacity]) {}
    // ------------------------------------------
    DynamicArray(initializer_list<T> list) : size(0), capacity(list.size()), data(new T[capacity]) {}
    // ------------------------------------------
    DynamicArray(unsigned int initialCapacity) : size(0), capacity(initialCapacity), data(new T[capacity]) {}
    // ------------------------------------------
    DynamicArray(unsigned int initialCapicity, const T value) : size(0), capacity(initialCapicity), data(new T[capacity])
    {
        unsigned int n = initialCapicity;
        for (unsigned int i = 0; i < n; i++)
            push(value);
    }
    // ------------------------------------------
    ~DynamicArray()
    {
        delete[] data;
    }
    // ------------------------------------------
    unsigned int getSize() const { return size; }
    // ------------------------------------------
    unsigned int getCapacity() const { return capacity; }
    // ------------------------------------------
    bool isEmpty() const { return (size == 0); }
    // ------------------------------------------
    void push_back(const T &value) { push(value); }
    // ------------------------------------------
    void pop_back() { pop(); }
    // ------------------------------------------
    T &at(unsigned int index) { return atIndex(index); }
    // ------------------------------------------
    T &operator[](unsigned int index)
    {
        if (index >= size)
            throw out_of_range("Index out of range");
        return data[index];
    }
    // ------------------------------------------
    void insertAt(unsigned int index, const T &value) { insertElementAt(index, value); }
    // ------------------------------------------
    void deleteAt(unsigned int index) { deleteElementAt(index); }
    // ------------------------------------------
    void print() const { printArray(); }
    // ------------------------------------------
};