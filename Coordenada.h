#ifndef COORDENADA_H 
#define COORDENADA_H
#include <string>
#include <vector>
#include <iostream> 

using namespace std;

class Coordenada {
protected:
    double x;
    double y;
    double z;

public:
    Coordenada();
    double getX() const;  
    double getY() const;  
    double getZ() const; 
    void setX(double x);
    void setY(double y);
    void setZ(double z);
    
    bool operator==(const Coordenada &c) const;
    friend std::ostream& operator<<(std::ostream& o, const Coordenada& c);
};

#endif
