// Guarda de inclusión
#ifndef LIST_LINKED_H
#define LIST_LINKED_H

#include <ostream>      // para std::ostream (operator<<)
#include <stdexcept>    // para std::out_of_range
#include "List.h"       // interfaz de la que heredamos
#include "Node.h"       // los nodos de la secuencia

// ListLinked "es una" List<T>
template <typename T>
class ListLinked : public List<T> {

    private:
        Node<T>* first;   // puntero al primer nodo (nullptr si la lista está vacía)
        int n;            // número de elementos

    public:
        // Constructor: lista vacía
        ListLinked() {
            first = nullptr;
            n = 0;
        }

        // Destructor: libera TODOS los nodos, uno a uno
        ~ListLinked() override {
            // Mientras quede algún nodo...
            while (first != nullptr) {
                Node<T>* aux = first->next;  // 1. aux apunta al siguiente
                delete first;                // 2. libero el primero
                first = aux;                 // 3. el siguiente pasa a ser el primero
            }                                // 4. repetir hasta el final
        }

        // Inserta e en la posición pos
        void insert(int pos, T e) override {
            // Posición válida: de 0 a n
            if (pos < 0 || pos > n) {
                throw std::out_of_range("Posición inválida!");
            }
            if (pos == 0) {
                // Insertar al principio: el nuevo nodo apunta al antiguo first
                // y pasa a ser el nuevo first
                first = new Node<T>(e, first);
            } else {
                // Avanzar hasta el nodo ANTERIOR a pos (posición pos-1)
                Node<T>* prev = first;
                for (int i = 0; i < pos - 1; i++) {
                    prev = prev->next;
                }
                // El nuevo nodo apunta a lo que apuntaba prev,
                // y prev pasa a apuntar al nuevo
                prev->next = new Node<T>(e, prev->next);
            }
            n++;
        }

        // Insertar al final = insertar en la posición n
        void append(T e) override {
            insert(n, e);
        }

        // Insertar al principio = insertar en la posición 0
        void prepend(T e) override {
            insert(0, e);
        }

        // Elimina y devuelve el elemento de pos
        T remove(int pos) override {
            // Posición válida: de 0 a n-1
            if (pos < 0 || pos > n - 1) {
                throw std::out_of_range("Posición inválida!");
            }
            Node<T>* borrar;   // nodo que vamos a eliminar
            if (pos == 0) {
                // Borrar el primero: first pasa al segundo
                borrar = first;
                first = first->next;
            } else {
                // Avanzar hasta el nodo ANTERIOR al que se borra
                Node<T>* prev = first;
                for (int i = 0; i < pos - 1; i++) {
                    prev = prev->next;
                }
                borrar = prev->next;          // el que se borra
                prev->next = borrar->next;    // "saltárselo" en la cadena
            }
            T dato = borrar->data;   // guardar el dato antes de liberar
            delete borrar;           // liberar la memoria del nodo
            n--;
            return dato;
        }

        // Devuelve el elemento de pos (recorriendo la lista)
        T get(int pos) override {
            if (pos < 0 || pos > n - 1) {
                throw std::out_of_range("Posición inválida!");
            }
            Node<T>* aux = first;
            for (int i = 0; i < pos; i++) {   // avanzar pos veces
                aux = aux->next;
            }
            return aux->data;
        }

        // Devuelve la posición de la primera aparición de e, o -1
        int search(T e) override {
            Node<T>* aux = first;
            int pos = 0;
            while (aux != nullptr) {
                if (aux->data == e) {
                    return pos;
                }
                aux = aux->next;
                pos++;
            }
            return -1;
        }

        // Vacía si no hay nodos
        bool empty() override {
            return n == 0;
        }

        // Número de elementos
        int size() override {
            return n;
        }

        // Operador [] → igual que get
        T operator[](int pos) {
            return get(pos);
        }

        // Operador << → mismo formato que ListArray (así los tests dan igual)
        friend std::ostream& operator<<(std::ostream &out, ListLinked<T> &list) {
            out << "List => [";
            Node<T>* aux = list.first;
            while (aux != nullptr) {
                out << aux->data;
                if (aux->next != nullptr) {
                    out << ", ";   // coma entre elementos, no tras el último
                }
                aux = aux->next;
            }
            out << "]";
            return out;
        }
};  // <- ; obligatorio

#endif  // LIST_LINKED_H
