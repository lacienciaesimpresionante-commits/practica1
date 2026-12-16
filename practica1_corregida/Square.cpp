#include "Square.h"
#include <cmath>
#include <stdexcept>
#include <iostream>

// Comprobar que los cuatro lados tienen la misma longitud
bool Square::check(Point2D *vertices)
{
    if (!vertices) return false;
    double l01 = Point2D::distance(vertices[0], vertices[1]);
    double l12 = Point2D::distance(vertices[1], vertices[2]);
    double l23 = Point2D::distance(vertices[2], vertices[3]);
    double l30 = Point2D::distance(vertices[3], vertices[0]);

    const double EPS = 1e-6;

    return vertices != nullptr && l01 > EPS &&
           std::fabs(l01 - l12) < EPS &&
           std::fabs(l12 - l23) < EPS &&
           std::fabs(l23 - l30) < EPS &&
           std::fabs(Point2D::distance(vertices[0],vertices[2])*Point2D::distance(vertices[0],vertices[2]) - 2*l01*l01) < EPS*(1+l01*l01);
}

// Constructor por defecto
Square::Square() : Rectangle()
{
    vs[0] = Point2D(-1, 1);
    vs[1] = Point2D(1, 1);
    vs[2] = Point2D(1, -1);
    vs[3] = Point2D(-1, -1);
}

// Constructor con parámetros
Square::Square(std::string color, Point2D *vertices)
    : Rectangle()
{
    if (!check(vertices))
        throw std::invalid_argument("Cuadrado invalido");

    set_color(color);

    for (int i = 0; i < N_VERTICES; i++)
        vs[i] = vertices[i];
}

// Modificar los vértices
void Square::set_vertices(Point2D *vertices)
{
    if (!check(vertices))
        throw std::invalid_argument("Cuadrado invalido");

    for (int i = 0; i < N_VERTICES; i++)
        vs[i] = vertices[i];
}

// Imprimir el cuadrado
void Square::print() { std::cout << *this << std::endl; }

// Sobrecarga del operador <<
std::ostream& operator<<(std::ostream &out, const Square &square)
{
    out << square.get_color() << " "
        << square.vs[0] << " "
        << square.vs[1] << " "
        << square.vs[2] << " "
        << square.vs[3];

    return out;
}
