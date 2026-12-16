#ifndef LIST_LINKED_H
#define LIST_LINKED_H

#include <ostream>
#include <stdexcept>

#include "List.h"
#include "Node.h"

template <typename T>
class ListLinked : public List<T> {

private:
    Node<T>* first;
    int n;

public:
    ListLinked() {
        first = nullptr;
        n = 0;
    }

    T operator [] (int pos) {
        if (pos < 0 || pos >= n) {
            throw std::out_of_range("Indice fuera de rango");
        }

        Node<T>* current = first;

        for (int i = 0; i < pos; i++) {
            current = current->next;
        }

        return current->data;
    }

    ~ListLinked() {
        Node<T>* aux;

        while (first != nullptr) {
            aux = first->next;
            delete first;
            first = aux;
        }
    }

    friend std::ostream& operator<<(std::ostream& out,const ListLinked<T>& list) {

        out << "[";

        Node<T>* current = list.first;

        while (current != nullptr) {
            out << current->data;

            if (current->next != nullptr) {
                out << ", ";
            }

            current = current->next;
        }

        out << "]";

        return out;
    }


    void insert(int pos,T e) override {
        if(pos<0 || pos>n) throw std::out_of_range("Indice fuera de rango");
        if(pos==0) first=new Node<T>(e,first);
        else { Node<T>* cur=first; for(int i=1;i<pos;i++) cur=cur->next; cur->next=new Node<T>(e,cur->next); }
        n++;
    }
    void append(T e) override { insert(n,e); }
    void prepend(T e) override { insert(0,e); }
    T get(int pos) override { return (*this)[pos]; }
    int search(T e) override { Node<T>* cur=first; for(int i=0;i<n;i++,cur=cur->next) if(cur->data==e) return i; return -1; }
    bool empty() override { return n==0; }
    int size() override { return n; }
    ListLinked(const ListLinked&)=delete;
    ListLinked& operator=(const ListLinked&)=delete;

    T remove(int pos) override {
        if (pos < 0 || pos >= n) {
            throw std::out_of_range("Indice fuera de rango");
        }

        Node<T>* current = first;
        Node<T>* previous = nullptr;

        for (int i = 0; i < pos; i++) {
            previous = current;
            current = current->next;
        }

        T value = current->data;

        if (previous == nullptr) {
            first = current->next;
        } else {
            previous->next = current->next;
        }

        delete current;
        n--;

        return value;
    }
};

#endif // LIST_LINKED_H
