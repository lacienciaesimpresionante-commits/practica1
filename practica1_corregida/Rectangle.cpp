#include "Rectangle.h"
#include <stdexcept>
#include <cmath>

// Comprobar si los vertices forman un rectangulo
bool Rectangle::check(Point2D *vertices)
{
    if (!vertices) return false;
    double l01 = Point2D::distance(vertices[0], vertices[1]);
    double l12 = Point2D::distance(vertices[1], vertices[2]);
    double l23 = Point2D::distance(vertices[2], vertices[3]);
    double l30 = Point2D::distance(vertices[3], vertices[0]);

    double d02 = Point2D::distance(vertices[0], vertices[2]);
    double d13 = Point2D::distance(vertices[1], vertices[3]);

    const double EPS = 1e-6;

    return vertices != nullptr && l01 > EPS &&
           l12 > EPS &&
           std::fabs(l01 - l23) < EPS &&
           std::fabs(l12 - l30) < EPS &&
           std::fabs(d02 - d13) < EPS &&
           std::fabs(d02*d02 - l01*l01 - l12*l12) < EPS * (1 + d02*d02);
}


// Constructor por defecto
Rectangle::Rectangle() : Shape()
{
    vs = new Point2D[N_VERTICES];

    vs[0] = Point2D(-1, 0.5);
    vs[1] = Point2D(1, 0.5);
    vs[2] = Point2D(1, -0.5);
    vs[3] = Point2D(-1, -0.5);
}


// Constructor con parametros
Rectangle::Rectangle(std::string color, Point2D *vertices)
    : Shape(color)
{
    if (!check(vertices))
        throw std::invalid_argument("Rectangulo invalido");

    vs = new Point2D[N_VERTICES];

    for (int i = 0; i < N_VERTICES; i++)
        vs[i] = vertices[i];
}


// Constructor de copia
Rectangle::Rectangle(const Rectangle &r)
    : Shape(r.get_color())
{
    vs = new Point2D[N_VERTICES];

    for (int i = 0; i < N_VERTICES; i++)
        vs[i] = r.vs[i];
}


// Destructor
Rectangle::~Rectangle()
{
    delete[] vs;
}


// Obtener un vertice
Point2D Rectangle::get_vertex(int ind) const
{
    if (ind < 0 || ind >= N_VERTICES)
        throw std::out_of_range("Indice fuera de rango");

    return vs[ind];
}


// Operador []
Point2D Rectangle::operator[](int ind) const
{
    if (ind < 0 || ind >= N_VERTICES)
        throw std::out_of_range("Indice fuera de rango");

    return vs[ind];
}


// Modificar vertices
void Rectangle::set_vertices(Point2D *vertices)
{
    if (!check(vertices))
        throw std::invalid_argument("Rectangulo invalido");

    for (int i = 0; i < N_VERTICES; i++)
        vs[i] = vertices[i];
}


// Operador de asignacion
Rectangle& Rectangle::operator=(const Rectangle &r)
{
    if (this != &r)
    {
        set_color(r.get_color());

        delete[] vs;

        vs = new Point2D[N_VERTICES];

        for (int i = 0; i < N_VERTICES; i++)
            vs[i] = r.vs[i];
    }

    return *this;
}


// Operador de salida
std::ostream& operator<<(std::ostream &out, const Rectangle &r)
{
    out << r.get_color() << " "
        << r.vs[0] << " "
        << r.vs[1] << " "
        << r.vs[2] << " "
        << r.vs[3];

    return out;
}


double Rectangle::area() const { return Point2D::distance(vs[0],vs[1]) * Point2D::distance(vs[1],vs[2]); }
double Rectangle::perimeter() const { return 2*(Point2D::distance(vs[0],vs[1])+Point2D::distance(vs[1],vs[2])); }
void Rectangle::translate(double incX,double incY) { for(int i=0;i<N_VERTICES;i++){ vs[i].x+=incX; vs[i].y+=incY; } }
void Rectangle::print() { std::cout << *this << std::endl; }
