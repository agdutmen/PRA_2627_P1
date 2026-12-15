#include <iostream>     // para std::cout
#include "Point2D.h"    // nuestra clase Point2D

int main(){
    // Mostrar true/false en lugar de 1/0
    std::cout << std::boolalpha;

    // Dos puntos: a en el origen y b en (1,1)
    Point2D a(0,0);
    Point2D b(1,1);

    // Imprime los puntos (usa nuestro operator<<)
    std::cout << "a = " << a << "; b = " << b << std::endl;
    // Distancia entre a y b (método static → Point2D::distance)
    std::cout << "d(a,b) = " << Point2D::distance(a, b) << std::endl; // 1.41421
    // Comparaciones (usan nuestros operator== y operator!=)
    std::cout << "a==b --> " << (a == b) << std::endl; // false
    std::cout << "a!=b --> " << (a != b) << std::endl; // true

    std::cout << std::endl;

    // Copia b en a → ahora los dos valen (1,1)
    a = b;

    // Repite las mismas comprobaciones
    std::cout << "a = " << a << "; b = " << b << std::endl;
    std::cout << "d(a,b) = " << Point2D::distance(a, b) << std::endl; // 0
    std::cout << "a==b --> " << (a == b) << std::endl; // true
    std::cout << "a!=b --> " << (a != b) << std::endl; // false
}
