#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include <string>

#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict : public Dict<V> {

private:

    // Arbol binario de busqueda
    BSTree<TableEntry<V>>* tree;

public:

    // CONSTRUCTOR
    BSTreeDict() {
        tree = new BSTree<TableEntry<V>>();
    }

    // DESTRUCTOR
    ~BSTreeDict() override {
        delete tree;
    }

    // NUMERO DE ELEMENTOS
    int entries() override {
        return tree->size();
    }

    // INSERTAR ELEMENTO
    void insert(std::string key, V value) override {

        TableEntry<V> entry(key, value);

        tree->insert(entry);
    }

    // BUSCAR ELEMENTO
    V search(std::string key) override {

        TableEntry<V> entry(key, V{});

        TableEntry<V> result = tree->search(entry);

        return result.value;
    }

    // ELIMINAR ELEMENTO
    V remove(std::string key) override {

        TableEntry<V> entry(key, V{});
        V value = tree->search(entry).value;
        tree->remove(entry);
        return value;
    }

    // OPERADOR []
    V operator[](std::string key) {
        return search(key);
    }

    // OPERADOR <<
    friend std::ostream& operator<<(std::ostream &out,
                                    const BSTreeDict<V> &bs) {

        out << *(bs.tree);

        return out;
    }

    // Evitar copias que puedan causar doble liberacion
    BSTreeDict(const BSTreeDict&) = delete;
    BSTreeDict& operator=(const BSTreeDict&) = delete;
};

#endif
