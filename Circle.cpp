#include "Circle.h"
#include <cmath>        // pow()
#include <stdexcept>    // std::invalid_argument

// Valor de pi que indica el enunciado
const double PI = 3.141592;

// Constructor por defecto: Shape() pone el color rojo,
// centro en (0,0) y radio 1
Circle::Circle() : Shape(), center(0, 0), radius(1) {}

// Constructor con parámetros: Shape(color) valida y guarda el color,
// y set_radius valida que el radio no sea negativo
Circle::Circle(std::string color, Point2D center, double radius)
    : Shape(color), center(center) {
    set_radius(radius);
}

// Devuelve el centro
Point2D Circle::get_center() const {
    return center;
}

// Cambia el centro
void Circle::set_center(Point2D p) {
    center = p;
}

// Devuelve el radio
double Circle::get_radius() const {
    return radius;
}

// Cambia el radio, sin permitir negativos
void Circle::set_radius(double r) {
    if (r < 0) {
        throw std::invalid_argument("El radio no puede ser negativo");
    }
    radius = r;
}

// Imprime el círculo: color, centro y radio
std::ostream& operator<<(std::ostream &out, const Circle &c) {
    out << "[Circle: color = " << c.color
        << "; center = " << c.center
        << "; radius = " << c.radius << "]";
    return out;
}

// Área: pi * r²
double Circle::area() const {
    return PI * pow(radius, 2);
}

// Perímetro: 2 * pi * r
double Circle::perimeter() const {
    return 2 * PI * radius;
}

// Mover el círculo = mover su centro
void Circle::translate(double incX, double incY) {
    center.x += incX;
    center.y += incY;
}

// print reutiliza el operator<<  (*this = este círculo)
void Circle::print() {
    std::cout << *this << std::endl;
}
