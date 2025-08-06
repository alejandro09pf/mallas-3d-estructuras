#include "NodoKD.h"

NodoKD::NodoKD() {
    Coordenada p;
    p.setX(0);
    p.setY(0);
    p.setZ(0);

    this->dato = p;
    this->hijoIzq = NULL;
    this->hijoDer = NULL;
}

NodoKD::NodoKD(Coordenada p) {
    this->dato = p;
    this->hijoIzq = NULL;
    this->hijoDer = NULL;
}

NodoKD::~NodoKD() {

}

Coordenada NodoKD::obtenerDato() {
    return dato;
}

void NodoKD::fijarDato(Coordenada val) {
    dato = val;
}

NodoKD* NodoKD::obtenerHijoIzq() {
    return hijoIzq;
}

void NodoKD::fijarHijoIzq(NodoKD* izq) {
    this->hijoIzq = izq;
}

NodoKD* NodoKD::obtenerHijoDer() {
    return hijoDer;
}

void NodoKD::fijarHijoDer(NodoKD* der) {
    this->hijoDer = der;
}

bool NodoKD::esHoja() {
    return (this->hijoDer == NULL) && (this->hijoIzq == NULL);
}

NodoKD::NodoKD(const NodoKD& otro) {
    this->dato = otro.dato;
    if (otro.hijoIzq != nullptr) {
        this->hijoIzq = new NodoKD(*otro.hijoIzq); 
    } else {
        this->hijoIzq = nullptr;
    }

    if (otro.hijoDer != nullptr) {
        this->hijoDer = new NodoKD(*otro.hijoDer); 
    } else {
        this->hijoDer = nullptr;
    }
}

NodoKD& NodoKD::operator=(const NodoKD& otro) {
    if (this == &otro) {
        return *this;
    }
    
    // Borrar hijos anteriores
    if (this->hijoIzq != nullptr) {
        delete this->hijoIzq;
    }
    if (this->hijoDer != nullptr) {
        delete this->hijoDer;
    }

    this->dato = otro.dato;

    // Copiar recursivamente los hijos
    if (otro.hijoIzq != nullptr) {
        this->hijoIzq = new NodoKD(*otro.hijoIzq);
    } else {
        this->hijoIzq = nullptr;
    }

    if (otro.hijoDer != nullptr) {
        this->hijoDer = new NodoKD(*otro.hijoDer);
    } else {
        this->hijoDer = nullptr;
    }

    return *this;
}