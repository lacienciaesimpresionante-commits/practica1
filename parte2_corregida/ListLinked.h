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
    ListLinked() : first(nullptr), n(0) {}
    ListLinked(const ListLinked&) = delete;
    ListLinked& operator=(const ListLinked&) = delete;
    ~ListLinked() override {
        while (first) { Node<T>* next = first->next; delete first; first = next; }
    }
    void insert(int pos, T e) override {
        if (pos < 0 || pos > n) throw std::out_of_range("Indice fuera de rango");
        if (pos == 0) first = new Node<T>(e, first);
        else {
            Node<T>* prev = first;
            for (int i = 1; i < pos; ++i) prev = prev->next;
            prev->next = new Node<T>(e, prev->next);
        }
        ++n;
    }
    void append(T e) override { insert(n, e); }
    void prepend(T e) override { insert(0, e); }
    T remove(int pos) override {
        if (pos < 0 || pos >= n) throw std::out_of_range("Indice fuera de rango");
        Node<T>* victim;
        if (pos == 0) { victim = first; first = first->next; }
        else {
            Node<T>* prev = first;
            for (int i = 1; i < pos; ++i) prev = prev->next;
            victim = prev->next;
            prev->next = victim->next;
        }
        T result = victim->data;
        delete victim;
        --n;
        return result;
    }
    T get(int pos) override {
        if (pos < 0 || pos >= n) throw std::out_of_range("Indice fuera de rango");
        Node<T>* cur = first;
        for (int i = 0; i < pos; ++i) cur = cur->next;
        return cur->data;
    }
    T operator[](int pos) { return get(pos); }
    int search(T e) override {
        Node<T>* cur = first;
        for (int i = 0; cur; ++i, cur = cur->next) if (cur->data == e) return i;
        return -1;
    }
    bool empty() override { return n == 0; }
    int size() override { return n; }
    friend std::ostream& operator<<(std::ostream& out, const ListLinked<T>& list) {
        out << "[";
        for (Node<T>* cur = list.first; cur; cur = cur->next) {
            out << cur->data;
            if (cur->next) out << ", ";
        }
        return out << "]";
    }
};
#endif
