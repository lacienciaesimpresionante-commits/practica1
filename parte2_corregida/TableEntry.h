#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

template <typename V>
class TableEntry {
public:
    std::string key;
    V value;

    // Constructor por defecto
    TableEntry() {
        key = "";
        value = V();
    }

    // Constructor con clave
    TableEntry(std::string key) {
        this->key = key;
        value = V();
    }

    // Constructor con clave y valor
    TableEntry(std::string key, V value) {
        this->key = key;
        this->value = value;
    }

    // El arbol ordena entradas por clave, no por valor.
    friend bool operator<(const TableEntry<V>& a, const TableEntry<V>& b) {
        return a.key < b.key;
    }
    friend bool operator>(const TableEntry<V>& a, const TableEntry<V>& b) {
        return a.key > b.key;
    }
    // Operador ==
    friend bool operator==(const TableEntry<V> &te1,
                           const TableEntry<V> &te2) {
        return te1.key == te2.key;
    }

    // Operador !=
    friend bool operator!=(const TableEntry<V> &te1,
                           const TableEntry<V> &te2) {
        return te1.key != te2.key;
    }

    // Operador <<
    friend std::ostream& operator<<(std::ostream &out,
                                    const TableEntry<V> &te) {
        out << "('" << te.key << "' => " << te.value << ")";
        return out;
    }
};

#endif
