#ifndef POINT2D_H
#define POINT2D_H

#include <ostream>   // para std::ostream

class Point2D {
    public:
        double x;   // coordenada x
        double y;   // coordenada y

        // Constructor con valores por defecto: Point2D p; → (0,0)
        Point2D(double x = 0.0, double y = 0.0);

        // Método de clase (static): distancia entre dos puntos
        // Se usa así: Point2D::distance(a, b)
        static double distance(const Point2D &a, const Point2D &b);

        // a == b → true si tienen las mismas coordenadas
        bool operator==(const Point2D &other);

        // a != b → true si alguna coordenada es distinta
        bool operator!=(const Point2D &other);

        // std::cout << p; → imprime (x,y)
        friend std::ostream& operator<<(std::ostream &out, const Point2D &p);
};

#endif  // POINT2D_H
