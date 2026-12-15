#include "Shape.h"
#include <stdexcept>    // para std::invalid_argument
#include <string>

// Constructor por defecto: color rojo (lista de inicialización)
Shape::Shape() : color("red") {}

// Constructor con color: reutiliza set_color, que ya valida
Shape::Shape(std::string color) {
    set_color(color);
}

// Devuelve el color
std::string Shape::get_color() const {
    return color;
}

// Cambia el color solo si es uno de los tres válidos
void Shape::set_color(std::string c) {
    if (c != "red" && c != "green" && c != "blue") {
        throw std::invalid_argument("Color no válido: " + c);
    }
    color = c;
}

// area, perimeter, translate y print NO se implementan aquí:
// son virtuales puros, los implementa cada figura concreta
