#include <iostream>   // para std::cout y std::endl
#include "Node.h"     // nuestra clase Node<T> (definición + implementación)

int main(){
    // Crea un nodo con 'A'. No se pasa next, así que vale nullptr.
    // first apunta a él → lista: A → nullptr
    Node<char>* first = new Node<char>('A');

    // Crea un nodo con 'R' cuyo next es el antiguo first (A).
    // first pasa a apuntar al nuevo → lista: R → A → nullptr
    first = new Node<char>('R', first);

    // Lo mismo con 'P' → lista: P → R → A → nullptr
    first = new Node<char>('P', first);

    std::cout << "Secuencia: ";

    // Recorrido de la lista:
    // aux es un puntero auxiliar que empieza en el primer nodo
    Node<char>* aux = first;

    // Mientras aux apunte a un nodo (no hemos llegado al final)...
    while (aux != nullptr){
        // ...imprime el dato del nodo actual
        // (aux->data equivale a (*aux).data)
        std::cout << aux->data << " ";
        // ...y avanza al siguiente nodo
        aux = aux->next;
    }

    std::cout << std::endl;   // salto de línea final
}
// Salida: Secuencia: P R A
