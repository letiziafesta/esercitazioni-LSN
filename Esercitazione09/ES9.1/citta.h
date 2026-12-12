#ifndef CITTA_H
#define CITTA_H

class Citta {

public:

    Citta();

    double get_x() const;
    double get_y() const;

    void set_x(double x);
    void set_y(double y);

private:

    double m_x;
    double m_y;
};


// Funzione per calcolare la distanza tra due città
double distanza(const Citta& c1, const Citta& c2);

#endif