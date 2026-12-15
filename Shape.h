#ifndef SHAPE_H
#define SHAPE_H

#include <string>       // para std::string
#include "Point2D.h"    // las figuras usan puntos

class Shape {
    protected:
        // Color de la figura: "red", "green" o "blue".
        // protected → accesible desde las clases hijas (Circle, Rectangle...)
        std::string color;

    public:
        // Constructor por defecto: figura roja
        Shape();

        // Constructor con color. Lanza std::invalid_argument si no es válido
        Shape(std::string color);

        // Destructor virtual: al hacer delete de un Shape* que apunta
        // a un Circle, se ejecuta también el destructor de Circle
        virtual ~Shape() = default;

        // Consultor del color (const: no modifica el objeto)
        std::string get_color() const;

        // Modificador del color. Lanza std::invalid_argument si no es válido
        void set_color(std::string c);

        // ---- Métodos virtuales puros: cada figura los implementa ----

        // Área de la figura
        virtual double area() const = 0;

        // Perímetro de la figura
        virtual double perimeter() const = 0;

        // Mueve la figura incX en el eje X e incY en el eje Y
        virtual void translate(double incX, double incY) = 0;

        // Imprime información de la figura
        virtual void print() = 0;
};  // <- ; obligatorio (la plantilla del enunciado lo olvida)

#endif  // SHAPE_H
