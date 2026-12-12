#include <cmath>
#include "citta.h"

using namespace std;


// Costruttore
Citta::Citta() {
    m_x = 0;
    m_y = 0;
}


// Getter della coordinata x
double Citta::get_x() const {
    return m_x;
}


// Getter della coordinata y
double Citta::get_y() const {
    return m_y;
}


// Setter della coordinata x
void Citta::set_x(double x) {
    m_x = x;
}


// Setter della coordinata y
void Citta::set_y(double y) {
    m_y = y;
}


// Distanza tra due città
double distanza(const Citta& c1, const Citta& c2) {

    double dx = c1.get_x() - c2.get_x();
    double dy = c1.get_y() - c2.get_y();

    return sqrt(dx * dx + dy * dy);
}