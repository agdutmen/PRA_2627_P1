#include <ostream>
#include <cmath>       // sqrt() y pow()
#include "Point2D.h"

// Constructor: "Point2D::" indica que es el método de la clase Point2D.
// Lista de inicialización: atributo x = parámetro x, atributo y = parámetro y
Point2D::Point2D(double x, double y) : x(x), y(y) {}

// Distancia euclídea: raíz((ax-bx)² + (ay-by)²)
// (static solo se pone en el .h, aquí no)
double Point2D::distance(const Point2D &a, const Point2D &b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// Iguales si coinciden x e y.
// "x" es la del objeto de la izquierda (this), "other.x" la del de la derecha
bool Point2D::operator==(const Point2D &other) {
    return x == other.x && y == other.y;
}

// Distintos = no iguales → reutilizamos ==
bool Point2D::operator!=(const Point2D &other) {
    return !(*this == other);
}

// Imprime el punto como (x,y).
// Es friend, NO es método de la clase → no lleva "Point2D::"
std::ostream& operator<<(std::ostream &out, const Point2D &p) {
    out << "(" << p.x << "," << p.y << ")";
    return out;
}
