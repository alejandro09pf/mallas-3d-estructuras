#include <iostream> 
#include "Coordenada.h"
#include <string>
#include <vector>

using namespace std;

Coordenada::Coordenada() : x(0), y(0), z(0) {}

// Getters con const
double Coordenada::getX() const {
    return x;
}

double Coordenada::getY() const {
    return y;
}

double Coordenada::getZ() const {
    return z;
}

void Coordenada::setX(double x) {
    this->x = x;
}

void Coordenada::setY(double y) {
    this->y = y;
}

void Coordenada::setZ(double z) {
    this->z = z;
}

bool Coordenada::operator==(const Coordenada &c) const {
    return (this->getX() == c.getX()) && (this->getY() == c.getY()) && (this->getZ() == c.getZ());
}

std::ostream& operator<<(std::ostream& o, const Coordenada& c) {
    o << "(" << c.getX() << ", " << c.getY() << ", " << c.getZ() << ")";
    return o;
}
