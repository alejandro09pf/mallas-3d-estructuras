#ifndef __ARBOLKD__H__
#define __ARBOLKD__H__
#include "NodoKD.h"
#include "Coordenada.h" 
#include <vector>
class ArbolKD {
protected:
    NodoKD *raiz;
    string nomO;

public:
    string getNombre();
    void setNombre(string nom);
    ArbolKD();
    ArbolKD(const ArbolKD& otro);  // Constructor de copia
    ArbolKD& operator=(const ArbolKD& otro);  // Operador de asignación
    ~ArbolKD();
    Coordenada datoRaiz();
    NodoKD *obtenerRaiz();
    void fijarRaiz(NodoKD *n_raiz);
    bool esVacio();
    bool insertar(Coordenada val);
    NodoKD *insertarRec(NodoKD* nodo, Coordenada val, bool& insertado, char dimension);
    void preOrden();
    void preOrden(NodoKD *nodo);
    void inOrden();
    void inOrden(NodoKD *nodo);
    void posOrden();
    void posOrden(NodoKD *nodo);
    void nivelOrden();
    // Metodos Segunda Entrega
    vector<Coordenada> inOrdenV();
    void VectinOrden(NodoKD* nodo, std::vector<Coordenada>& resultado);
    void vaciarArbol();
    void borrarNodos(NodoKD* nodo);
    // Metodos Finales Segunda Entrega 
    Coordenada CMC(double x, double y, double z);
    void CoordenadaMasCercana(NodoKD* nodo, Coordenada target, Coordenada& mejor, double& mejorDist, int depth);
};

#endif
