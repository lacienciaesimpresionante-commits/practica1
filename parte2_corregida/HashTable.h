#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>

#include "Dict.h"
#include "TableEntry.h"
#include "ListLinked.h"   // Ajusta la ruta si es necesario

template <typename V>
class HashTable : public Dict<V> {

private:
    int n;
    int max;
    ListLinked<TableEntry<V>>* table;

    int h(std::string key) {
        unsigned long long sum = 0;
        for (unsigned char c : key) {
            sum = (sum + c) % static_cast<unsigned long long>(max);
        }
        return static_cast<int>(sum);
    }

public:

    HashTable(int size) {
        n = 0;
        if (size <= 0) throw std::invalid_argument("Capacity must be positive");
        max = size;
        table = new ListLinked<TableEntry<V>>[max];
    }

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;
    ~HashTable() override {
        delete[] table;
    }

    void insert(std::string key, V value) override {

        int pos = h(key);

        TableEntry<V> entry(key);

        for (int i = 0; i < table[pos].size(); i++) {
            if (table[pos][i] == entry) {
                throw std::runtime_error("Key already exists");
            }
        }

        table[pos].append(TableEntry<V>(key, value));
        n++;
    }

    V search(std::string key) override {

        int pos = h(key);

        TableEntry<V> entry(key);

        for (int i = 0; i < table[pos].size(); i++) {

            if (table[pos][i] == entry) {
                return table[pos][i].value;
            }
        }

        throw std::runtime_error("Key not found");
    }

    V remove(std::string key) override {

        int pos = h(key);

        TableEntry<V> entry(key);

        for (int i = 0; i < table[pos].size(); i++) {

            if (table[pos][i] == entry) {

                V value = table[pos][i].value;

                table[pos].remove(i);

                n--;

                return value;
            }
        }

        throw std::runtime_error("Key not found");
    }

    int entries() override {
        return n;
    }

    int capacity() {
        return max;
    }

    V operator[](std::string key) {
        return search(key);
    }

    friend std::ostream& operator<<(
        std::ostream &out,
        const HashTable<V> &ht) {

        out << "Entries: " << ht.n
            << ", Capacity: " << ht.max << std::endl;

        for (int i = 0; i < ht.max; i++) {

            out << "[" << i << "] ";

            for (int j = 0; j < ht.table[i].size(); j++) {
                out << ht.table[i][j] << " ";
            }

            out << std::endl;
        }

        return out;
    }
};

#endif
