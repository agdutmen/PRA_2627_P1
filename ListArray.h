// Guarda de inclusión: evita que el fichero se incluya dos veces
#ifndef LISTARRAY_H
#define LISTARRAY_H

#include <ostream>      // para std::ostream (operator<<)
#include <stdexcept>    // para std::out_of_range
#include "List.h"       // la interfaz de la que heredamos

// Plantilla: T es el tipo de los elementos (int, double, Shape*...)
// ListArray "es una" List<T> → hereda públicamente de ella
template <typename T>
class ListArray : public List<T> {

    private:
        T* arr;                         // puntero al array dinámico con los elementos
        int max;                        // tamaño total del array (capacidad)
        int n;                          // número de elementos que hay de verdad
        static const int MINSIZE = 2;   // tamaño mínimo del array (igual para todas las listas)

        // Redimensiona el array a new_size posiciones
        void resize(int new_size) {
            // 1. Crear un array nuevo con el tamaño pedido
            T* nuevo = new T[new_size];
            // 2. Copiar los n elementos del array viejo al nuevo
            for (int i = 0; i < n; i++) {
                nuevo[i] = arr[i];
            }
            // 3. Liberar la memoria del array viejo
            delete[] arr;
            // 4. Hacer que arr apunte al array nuevo
            arr = nuevo;
            // 5. Actualizar la capacidad
            max = new_size;
        }

    public:
        // Constructor: reserva un array de MINSIZE elementos y la lista empieza vacía
        ListArray() {
            arr = new T[MINSIZE];
            max = MINSIZE;
            n = 0;
        }

        // Destructor: libera el array (delete[] porque se creó con new[])
        ~ListArray() override {
            delete[] arr;
        }

        // Inserta e en la posición pos, desplazando a la derecha lo que haya desde pos
        void insert(int pos, T e) override {
            // Posición válida: de 0 a n (n = insertar al final)
            if (pos < 0 || pos > n) {
                throw std::out_of_range("Posición inválida!");
            }
            // Si el array está lleno, duplicamos su tamaño
            if (n == max) {
                resize(max * 2);
            }
            // Desplazar a la derecha desde el final hasta pos
            // (empezando por el final para no pisar datos)
            for (int i = n; i > pos; i--) {
                arr[i] = arr[i - 1];
            }
            arr[pos] = e;   // colocar el elemento en el hueco
            n++;            // hay un elemento más
        }

        // Insertar al final = insertar en la posición n
        void append(T e) override {
            insert(n, e);
        }

        // Insertar al principio = insertar en la posición 0
        void prepend(T e) override {
            insert(0, e);
        }

        // Elimina y devuelve el elemento de pos, desplazando a la izquierda lo de detrás
        T remove(int pos) override {
            // Posición válida: de 0 a n-1
            if (pos < 0 || pos > n - 1) {
                throw std::out_of_range("Posición inválida!");
            }
            T eliminado = arr[pos];     // guardar el elemento antes de pisarlo
            // Desplazar a la izquierda desde pos hasta el final
            for (int i = pos; i < n - 1; i++) {
                arr[i] = arr[i + 1];
            }
            n--;                        // hay un elemento menos
            // Si el array queda "demasiado vacío" (menos de 1/4 ocupado),
            // lo reducimos a la mitad, pero nunca por debajo de MINSIZE
            if (n < max / 4 && max / 2 >= MINSIZE) {
                resize(max / 2);
            }
            return eliminado;
        }

        // Devuelve el elemento de pos sin eliminarlo
        T get(int pos) override {
            if (pos < 0 || pos > n - 1) {
                throw std::out_of_range("Posición inválida!");
            }
            return arr[pos];
        }

        // Devuelve la posición de la primera aparición de e, o -1 si no está
        int search(T e) override {
            for (int i = 0; i < n; i++) {
                if (arr[i] == e) {
                    return i;
                }
            }
            return -1;
        }

        // La lista está vacía si no tiene elementos
        bool empty() override {
            return n == 0;
        }

        // Número de elementos
        int size() override {
            return n;
        }

        // Operador [] → lista[pos], hace lo mismo que get(pos)
        T operator[](int pos) {
            return get(pos);    // reutilizamos get (ya comprueba el rango)
        }

        // Operador << → permite hacer std::cout << lista;
        // Es friend para poder acceder a arr y n, que son privados.
        // Se define aquí dentro porque es más sencillo con plantillas.
        friend std::ostream& operator<<(std::ostream &out, ListArray<T> &list) {
            out << "List => [";
            for (int i = 0; i < list.n; i++) {
                out << list.arr[i];
                if (i < list.n - 1) {
                    out << ", ";    // coma entre elementos, no después del último
                }
            }
            out << "]";
            return out;             // se devuelve out para poder encadenar: cout << a << b
        }
};  // <- ; obligatorio al cerrar la clase

#endif  // LISTARRAY_H
