#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T>
class BSTree {

private:

    // Atributos
    int nelem;
    BSNode<T>* root;

    // BUSQUEDA
    BSNode<T>* search(BSNode<T>* n, T e) const {

        if (n == nullptr) {
            throw std::runtime_error("Elemento no encontrado");
        }

        if (e < n->elem) {
            return search(n->left, e);
        }

        if (e > n->elem) {
            return search(n->right, e);
        }

        return n;
    }

    // INSERCION
    BSNode<T>* insert(BSNode<T>* n, T e) {

        if (n == nullptr) {
            nelem++;
            return new BSNode<T>(e);
        }

        if (e < n->elem) {
            n->left = insert(n->left, e);
        }
        else if (e > n->elem) {
            n->right = insert(n->right, e);
        }
        else {
            throw std::runtime_error("Elemento duplicado");
        }

        return n;
    }

    // RECORRIDO INORDEN
    void print_inorder(std::ostream &out, BSNode<T>* n) const {

        if (n != nullptr) {
            print_inorder(out, n->left);
            out << n->elem << " ";
            print_inorder(out, n->right);
        }
    }

    // ELEMENTO MAXIMO
    T max(BSNode<T>* n) const {

        if (n == nullptr) {
            throw std::runtime_error("Arbol vacio");
        }

        if (n->right == nullptr) {
            return n->elem;
        }

        return max(n->right);
    }

    // ELIMINAR ELEMENTO MAXIMO
    BSNode<T>* remove_max(BSNode<T>* n) {

        if (n == nullptr) {
            throw std::runtime_error("Arbol vacio");
        }

        if (n->right == nullptr) {
            BSNode<T>* aux = n->left;
            delete n;
            return aux;
        }

        n->right = remove_max(n->right);

        return n;
    }

    // ELIMINACION
    BSNode<T>* remove(BSNode<T>* n, T e) {

        if (n == nullptr) {
            throw std::runtime_error("Elemento no encontrado");
        }

        if (e < n->elem) {
            n->left = remove(n->left, e);
        }
        else if (e > n->elem) {
            n->right = remove(n->right, e);
        }
        else {

            // Caso 1: no tiene hijo izquierdo
            if (n->left == nullptr) {
                BSNode<T>* aux = n->right;
                delete n;
                nelem--;
                return aux;
            }

            // Caso 2: no tiene hijo derecho
            if (n->right == nullptr) {
                BSNode<T>* aux = n->left;
                delete n;
                nelem--;
                return aux;
            }

            // Caso 3: tiene dos hijos
            n->elem = max(n->left);
            n->left = remove_max(n->left);
            nelem--;
        }

        return n;
    }

    // LIBERACION DE MEMORIA
    void delete_cascade(BSNode<T>* n) {

        if (n != nullptr) {
            delete_cascade(n->left);
            delete_cascade(n->right);
            delete n;
        }
    }

public:

    // CONSTRUCTOR
    BSTree() {
        root = nullptr;
        nelem = 0;
    }

    // TAMAÑO
    int size() const {
        return nelem;
    }

    // BUSQUEDA
    T search(T e) const {
        return search(root, e)->elem;
    }

    // OPERADOR []
    T operator[](T e) const {
        return search(e);
    }

    // INSERCION
    void insert(T e) {
        root = insert(root, e);
    }

    // ELIMINACION
    void remove(T e) {
        root = remove(root, e);
    }

    // OPERADOR <<
    friend std::ostream& operator<<(std::ostream &out,
                                    const BSTree<T> &bst) {

        bst.print_inorder(out, bst.root);
        return out;
    }

    // DESTRUCTOR
    ~BSTree() {
        delete_cascade(root);
    }

    // Evita copias superficiales que provocarian doble liberacion
    BSTree(const BSTree&) = delete;
    BSTree& operator=(const BSTree&) = delete;
};

#endif
