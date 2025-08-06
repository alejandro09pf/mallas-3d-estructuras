#ifndef __NODOKD__H__
#define __NODOKD__H__
#include "Coordenada.h" 

class NodoKD {
    protected:
        Coordenada dato;  
        NodoKD* hijoIzq;
        NodoKD* hijoDer;
    public:
        NodoKD();
        NodoKD(Coordenada val);  
        ~NodoKD();
        NodoKD(const NodoKD& otro); // Constructor de copia
        NodoKD& operator=(const NodoKD& otro); // Operador de asignación
        bool esHoja();
        Coordenada obtenerDato();  
        void fijarDato(Coordenada val);  
        NodoKD* obtenerHijoIzq();
        NodoKD* obtenerHijoDer();
        void fijarHijoIzq(NodoKD* izq);
        void fijarHijoDer(NodoKD* der);
};

#endif
