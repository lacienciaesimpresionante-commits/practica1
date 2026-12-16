#ifndef LISTARRAY_H
#define LISTARRAY_H

#include <iostream>
#include <stdexcept>
#include "List.h"

template <typename T>
class ListArray : public List<T> {

private:
    T* arr;
    int max;
    int n;

    static const int MINSIZE = 2;

    // Cambiar la capacidad del array
    void resize(int new_size) {

        if (new_size < MINSIZE) {
            new_size = MINSIZE;
        }

        T* newarray = new T[new_size];

        for (int i = 0; i < n && i < new_size; i++) {
            newarray[i] = arr[i];
        }

        delete[] arr;

        arr = newarray;
        max = new_size;
    }

public:

    // Constructor
    ListArray() {
        n = 0;
        max = MINSIZE;
        arr = new T[max];
    }

    // Insertar un elemento en una posicion
    void insert(int pos, T e) override {

        if (pos < 0 || pos > n) {
            throw std::out_of_range("Indice fuera de rango");
        }

        if (n == max) {
            resize(max * 2);
        }

        for (int i = n; i > pos; i--) {
            arr[i] = arr[i - 1];
        }

        arr[pos] = e;
        n++;
    }

    // Insertar al final
    void append(T e) override {
        insert(n, e);
    }

    // Insertar al principio
    void prepend(T e) override {
        insert(0, e);
    }

    // Eliminar un elemento
    T remove(int pos) override {

        if (pos < 0 || pos >= n) {
            throw std::out_of_range("Indice fuera de rango");
        }

        T dato = arr[pos];

        for (int i = pos; i < n - 1; i++) {
            arr[i] = arr[i + 1];
        }

        n--;

        if (n <= max / 4 && max > MINSIZE) {
            resize(max / 2);
        }

        return dato;
    }

    // Obtener un elemento
    T get(int pos) override {

        if (pos < 0 || pos >= n) {
            throw std::out_of_range("Indice fuera de rango");
        }

        return arr[pos];
    }

    // Buscar un elemento
    int search(T e) override {

        for (int i = 0; i < n; i++) {

            if (arr[i] == e) {
                return i;
            }
        }

        return -1;
    }

    // Comprobar si esta vacia
    bool empty() override {
        return n == 0;
    }

    // Obtener numero de elementos
    int size() override {
        return n;
    }

    // Operador []
    T operator[](int pos) {
        return get(pos);
    }

    // Operador <<
    friend std::ostream& operator<<(
        std::ostream &out,
        const ListArray<T> &list) {

        out << "[ ";

        for (int i = 0; i < list.n; i++) {
            out << list.arr[i] << " ";
        }

        out << "]";

        return out;
    }

    // Destructor
    ~ListArray() override {
        delete[] arr;
    }

    // Evitar copias superficiales
    ListArray(const ListArray&) = delete;
    ListArray& operator=(const ListArray&) = delete;
};

#endif
