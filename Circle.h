#ifndef CIRCLE_H
#define CIRCLE_H

#include <iostream>    // para std::ostream y std::cout (en print)
#include "Shape.h"     // clase base (ya incluye Point2D.h)

// Circle "es una" Shape
class Circle : public Shape {
    private:
        Point2D center;   // centro del círculo
        double radius;    // radio

    public:
        // Constructor por defecto: color por defecto (rojo), centro (0,0), radio 1
        Circle();

        // Constructor con parámetros. Lanza std::invalid_argument si radius < 0
        Circle(std::string color, Point2D center, double radius);

        // Consultor y modificador del centro
        Point2D get_center() const;
        void set_center(Point2D p);

        // Consultor y modificador del radio (set lanza excepción si r < 0)
        double get_radius() const;
        void set_radius(double r);

        // Operador << → std::cout << circulo;
        friend std::ostream& operator<<(std::ostream &out, const Circle &c);

        // ---- Métodos heredados de Shape (override) ----
        double area() const override;
        double perimeter() const override;
        void translate(double incX, double incY) override;
        void print() override;
};

#endif  // CIRCLE_H
