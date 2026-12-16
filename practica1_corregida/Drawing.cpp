#include "Drawing.h"

// Constructor
Drawing::Drawing() {
    shapes = new ListArray<Shape*>();
}

// Destructor
Drawing::~Drawing() {
    for (int i = 0; i < shapes->size(); i++) {
        delete shapes->get(i);
    }

    delete shapes;
}

// Añadir una figura al principio
void Drawing::add_front(Shape* shape) {
    shapes->insert(0, shape);
}

// Añadir una figura al final
void Drawing::add_back(Shape* shape) {
    shapes->append(shape);
}

// Mostrar todas las figuras
void Drawing::print_all() const {
    for (int i = 0; i < shapes->size(); i++) {
        shapes->get(i)->print();
    }
}

// Calcular el área total de los círculos
double Drawing::get_area_all_circles() const {
    double areaTotal = 0.0;

    for (int i = 0; i < shapes->size(); i++) {
        Circle* c = dynamic_cast<Circle*>(shapes->get(i));

        if (c != nullptr) {
            areaTotal += c->area();
        }
    }

    return areaTotal;
}

void Drawing::move_squares(double incX,double incY) {
 for(int i=0;i<shapes->size();i++){ Square* s=dynamic_cast<Square*>(shapes->get(i)); if(s) s->translate(incX,incY); }
}
