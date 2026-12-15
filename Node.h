// Guarda de inclusión
#ifndef NODE_H
#define NODE_H

#include <ostream>   // para std::ostream (operator<<)

// Plantilla: T es el tipo del dato que guarda el nodo
template <typename T>
class Node {
    public:
        T data;          // el elemento almacenado
        Node<T>* next;   // puntero al siguiente nodo (nullptr si es el último)

        // Constructor. Si no se pasa next, vale nullptr por defecto.
        // ": data(data), next(next)" es la LISTA DE INICIALIZACIÓN:
        // inicializa el atributo data con el parámetro data, y el
        // atributo next con el parámetro next (aunque se llamen igual,
        // fuera del paréntesis es el atributo y dentro es el parámetro)
        Node(T data, Node<T>* next = nullptr) : data(data), next(next) {}

        // Operador << → permite hacer std::cout << nodo;
        // Solo imprime el dato. Es friend y se define dentro de la clase
        // (lo más sencillo con plantillas).
        friend std::ostream& operator<<(std::ostream &out, const Node<T> &node) {
            out << node.data;
            return out;   // se devuelve out para poder encadenar
        }
};  // <- ; obligatorio

#endif  // NODE_H
