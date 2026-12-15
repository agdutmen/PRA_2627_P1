// Guarda de inclusión: si LIST_H no está definido, lo define
// y procesa el fichero. Si ya estaba definido (el fichero ya
// se había incluido antes), se salta todo hasta el #endif.
#ifndef LIST_H
#define LIST_H

// Plantilla: T es un tipo genérico que se decide al usar la
// clase (List<int>, List<double>, List<Shape*>...)
template <typename T>
class List {
    public:
        // Inserta e en la posición pos.
        // Lanza std::out_of_range si pos no está en [0, size()]
        virtual void insert(int pos, T e) = 0;

        // Inserta e al final de la lista
        virtual void append(T e) = 0;

        // Inserta e al principio de la lista
        virtual void prepend(T e) = 0;

        // Elimina y devuelve el elemento de la posición pos.
        // Lanza std::out_of_range si pos no está en [0, size()-1]
        virtual T remove(int pos) = 0;

        // Devuelve (sin eliminarlo) el elemento de la posición pos.
        // Lanza std::out_of_range si pos no está en [0, size()-1]
        virtual T get(int pos) = 0;

        // Devuelve la posición de la primera ocurrencia de e,
        // o -1 si no está en la lista
        virtual int search(T e) = 0;

        // Devuelve true si la lista está vacía
        virtual bool empty() = 0;

        // Devuelve el número de elementos de la lista
        virtual int size() = 0;

        // Destructor virtual: así, al hacer delete de un List<T>*
        // que apunta a un ListArray o ListLinked, se llama también
        // al destructor de la clase hija y se libera bien la memoria.
        // "= default" → usa el destructor por defecto (no hace nada extra)
        virtual ~List() = default;
};  // <- este ; es obligatorio tras cerrar una clase

#endif  // LIST_H
