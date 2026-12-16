#ifndef DICT_H
#define DICT_H

#include <string>
#include <stdexcept>

template <typename V>
class Dict {
public:
    // Destructor virtual
    virtual ~Dict() {}

    // Inserta un par clave -> valor
    virtual void insert(std::string key, V value) = 0;

    // Busca una clave y devuelve su valor asociado
    virtual V search(std::string key) = 0;

    // Elimina una clave y devuelve su valor asociado
    virtual V remove(std::string key) = 0;

    // Devuelve el número de entradas del diccionario
    virtual int entries() = 0;
};

#endif
