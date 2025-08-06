#include "ArbolKD.h"
#include <queue>
#include <cmath> 
#include <iostream>

// get Nombre
string ArbolKD::getNombre(){
    return(nomO);
}
// Setter Nombre
void ArbolKD::setNombre(string nom){
    this->nomO=nom;
}

ArbolKD::ArbolKD() {
    this->raiz = NULL;
    this->nomO="";
}

ArbolKD::~ArbolKD() {
    if (this->raiz != NULL) {
        borrarNodos(this->raiz);
        this->raiz = NULL;
        this->nomO="";
    }
}

bool ArbolKD::esVacio() {
    return this->raiz == NULL;
}

Coordenada ArbolKD::datoRaiz() {
    return (this->raiz)->obtenerDato();
}

void ArbolKD::fijarRaiz(NodoKD* nodo) {
    this->raiz = nodo;
}

NodoKD* ArbolKD::obtenerRaiz() {
    return this->raiz;
}

bool ArbolKD::insertar(Coordenada val) {
    bool insertado = false;
    this->raiz = insertarRec(this->raiz, val, insertado, 'x');
    return insertado;
}

NodoKD* ArbolKD::insertarRec(NodoKD* nodo, Coordenada val, bool& insertado, char dimension) {
    if (nodo == NULL) {
        insertado = true;
        return new NodoKD(val);
    }

    if (val.getX() == nodo->obtenerDato().getX() && val.getY() == nodo->obtenerDato().getY() && val.getZ() == nodo->obtenerDato().getZ()) {
        insertado = false;
        return nodo;
    }

    if (dimension == 'x') {
        if (val.getX() <= nodo->obtenerDato().getX()) {
            nodo->fijarHijoIzq(insertarRec(nodo->obtenerHijoIzq(), val, insertado, 'y'));
        } else {
            nodo->fijarHijoDer(insertarRec(nodo->obtenerHijoDer(), val, insertado, 'y'));
        }
    } else if (dimension == 'y') {
        if (val.getY() <= nodo->obtenerDato().getY()) {
            nodo->fijarHijoIzq(insertarRec(nodo->obtenerHijoIzq(), val, insertado, 'z'));
        } else {
            nodo->fijarHijoDer(insertarRec(nodo->obtenerHijoDer(), val, insertado, 'z'));
        }
    } else if (dimension == 'z') {
        if (val.getZ() <= nodo->obtenerDato().getZ()) {
            nodo->fijarHijoIzq(insertarRec(nodo->obtenerHijoIzq(), val, insertado, 'x'));
        } else {
            nodo->fijarHijoDer(insertarRec(nodo->obtenerHijoDer(), val, insertado, 'x'));
        }
    }

    return nodo;
}

void ArbolKD::preOrden() {
    if(!this->esVacio()) {
        this->preOrden(this->raiz);
    }
}


void ArbolKD::preOrden(NodoKD* nodo) {
    std::cout << nodo->obtenerDato() << " ";

    if (nodo->obtenerHijoIzq() != NULL) {
        this->preOrden(nodo->obtenerHijoIzq());
    }

    if (nodo->obtenerHijoDer() != NULL) {
        this->preOrden(nodo->obtenerHijoDer());
    }
}


void ArbolKD::inOrden() {
    if (!this->esVacio()) {
        this->inOrden(this->raiz);
    }
}


void ArbolKD::inOrden(NodoKD *nodo) {
    if (nodo != NULL) {
        this->inOrden(nodo->obtenerHijoIzq());
        std::cout << nodo->obtenerDato() << " ";
        this->inOrden(nodo->obtenerHijoDer());
    }
}


void ArbolKD::posOrden() {
    if(!this->esVacio()) {
        this->posOrden(this->raiz);
    }
}


void ArbolKD::posOrden(NodoKD *nodo) {
    if (nodo->obtenerHijoIzq() != NULL) {
        this->posOrden(nodo->obtenerHijoIzq());
    }

    if (nodo->obtenerHijoDer() != NULL) {
        this->posOrden(nodo->obtenerHijoDer());
    }

    std::cout << nodo->obtenerDato() << " ";
}


void ArbolKD::nivelOrden() {
    if (!this->esVacio()) {
        std::queue<NodoKD*> cola;
        cola.push(this->raiz);
        NodoKD* nodo;

        while(!cola.empty()) {
            nodo = cola.front();
            cola.pop();
            std::cout << nodo->obtenerDato() << " ";

            if (nodo->obtenerHijoIzq() != NULL) {
                cola.push(nodo->obtenerHijoIzq());
            }

            if (nodo->obtenerHijoDer() != NULL) {
                cola.push(nodo->obtenerHijoDer());
            }
        }
    }
}
void ArbolKD::vaciarArbol() {
    if (!this->esVacio()) {
        borrarNodos(this->raiz);
        this->raiz = NULL;
        this->nomO="";
    }
}

void ArbolKD::borrarNodos(NodoKD* nodo) {
    if (nodo != NULL) {
        borrarNodos(nodo->obtenerHijoIzq()); 
        borrarNodos(nodo->obtenerHijoDer()); 
        delete nodo;
    }
}

// Constructor de copia
ArbolKD::ArbolKD(const ArbolKD& otro) {
    if (otro.raiz != nullptr) {
        this->raiz = new NodoKD(*otro.raiz); 
    } else {
        this->raiz = nullptr;
    }
    this->nomO = otro.nomO; 
}

// Operador de asignación
ArbolKD& ArbolKD::operator=(const ArbolKD& otro) {
    if (this == &otro) {
        return *this;
    }
    
    vaciarArbol();
    
    if (otro.raiz != nullptr) {
        this->raiz = new NodoKD(*otro.raiz);
    } else {
        this->raiz = nullptr;
    }
    this->nomO = otro.nomO;
     return *this; 
}
// Metodos Entrega 2
std::vector<Coordenada> ArbolKD::inOrdenV() {
    std::vector<Coordenada> resultado;
    if (!this->esVacio()) {
        this->VectinOrden(this->raiz, resultado);
    }
    return resultado;
}
void ArbolKD::VectinOrden(NodoKD* nodo, std::vector<Coordenada>& resultado) {
    if (nodo != NULL) {
        this->VectinOrden(nodo->obtenerHijoIzq(), resultado);
        resultado.push_back(nodo->obtenerDato()); 
        this->VectinOrden(nodo->obtenerHijoDer(), resultado);
    }
}
// Función para encontrar la coordenada más cercana a un punto (x, y, z)
Coordenada ArbolKD::CMC(double x, double y, double z) {
    if (this->esVacio()) {
        cout<<"El árbol está vacío."<<endl;
    }
    Coordenada target;
    target.setX(x);
    target.setY(y);
    target.setZ(z);

    Coordenada mejor = this->raiz->obtenerDato();

    double mejorDist = sqrt(pow(target.getX() - mejor.getX(), 2) +
                            pow(target.getY() - mejor.getY(), 2) +
                            pow(target.getZ() - mejor.getZ(), 2));

    CoordenadaMasCercana(this->raiz, target, mejor, mejorDist, 0);

    return mejor;
}


void ArbolKD::CoordenadaMasCercana(NodoKD* nodo, Coordenada target, Coordenada& mejor, double& mejorDist, int depth) {
    if (nodo == nullptr) {
        return;
    }

    // Calcular la distancia euclidiana entre el nodo actual y el objetivo
    double distActual = sqrt(pow(target.getX() - nodo->obtenerDato().getX(), 2) +
                             pow(target.getY() - nodo->obtenerDato().getY(), 2) +
                             pow(target.getZ() - nodo->obtenerDato().getZ(), 2));

    // Si la distancia actual es menor que la mejor distancia encontrada, actualizamos la mejor coordenada
    if (distActual < mejorDist) {
        mejor = nodo->obtenerDato();
        mejorDist = distActual;
    }

    // Alternar entre las dimensiones: Para saber con que coordenada comparar
    int dim = depth % 3;

    NodoKD* proximo = nullptr;
    NodoKD* otro = nullptr;

    // Decidir en qué rama buscar primero, según la dimensión actual
    if (dim == 0) {
        if (target.getX() <= nodo->obtenerDato().getX()) {
            proximo = nodo->obtenerHijoIzq();
            otro = nodo->obtenerHijoDer();
        } else {
            proximo = nodo->obtenerHijoDer();
            otro = nodo->obtenerHijoIzq();
        }
    } else if (dim == 1) {
        if (target.getY() <= nodo->obtenerDato().getY()) {
            proximo = nodo->obtenerHijoIzq();
            otro = nodo->obtenerHijoDer();
        } else {
            proximo = nodo->obtenerHijoDer();
            otro = nodo->obtenerHijoIzq();
        }
    } else if (dim == 2) {
        if (target.getZ() <= nodo->obtenerDato().getZ()) {
            proximo = nodo->obtenerHijoIzq();
            otro = nodo->obtenerHijoDer();
        } else {
            proximo = nodo->obtenerHijoDer();
            otro = nodo->obtenerHijoIzq();
        }
    }

    // Buscar recursivamente en la rama más prometedora
    CoordenadaMasCercana(proximo, target, mejor, mejorDist, depth + 1);

    // Verificar si es necesario buscar en otra rama
    if ((dim == 0 && abs(target.getX() - nodo->obtenerDato().getX()) < mejorDist) ||
        (dim == 1 && abs(target.getY() - nodo->obtenerDato().getY()) < mejorDist) ||
        (dim == 2 && abs(target.getZ() - nodo->obtenerDato().getZ()) < mejorDist)) {
        CoordenadaMasCercana(otro, target, mejor, mejorDist, depth + 1);
    }
}
