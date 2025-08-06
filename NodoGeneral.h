#ifndef __NODOGENERAL_H__
#define __NODOGENERAL_H__
#include <iostream>
#include <vector>
#include <utility>

using namespace std;

template< class T, class W >
class NodoGeneral{
    public:
    string nomO;
    vector<T>vertices;
    vector<vector<pair<int, W>>> adjVect; 
    
    public:
    string getNombre();
    void setNombre(string nom);
    // Constructor
    NodoGeneral();
    // Cantidad Vertices
    int cantVert();
    // Cantidad Aristas
    int cantArist();
    // Insertar Vertice:
    bool insertarVert(T vertice);  
    // Insertar Arista:
    bool insertarArista(T origen, T destino, W costo); 
    // Buscar vertice
    int buscarVert(T vert); 
    // Buscar arista
    bool buscarArista(T origen, T destino, W& costo);
    // Eliminar vértice
    bool eliminarVertice(T vertice); 
    // Eliminar arista
    bool eliminarArista(T origen, T destino);
    // Recorrido Plano
    void recorridoPlano();
    // Crear Matriz de Adyacencia
    vector<vector<W>> matrizAdyacencia();
    // Crear Matriz de Predesesores
    vector<vector<int>>matrizPredecesores(vector<vector<W>>& matrizAdy);
    // Floid-Marshall
    void floidMarshall();
    // Obtener vértice por índice
    T& ObtenerVertice(int indice);
    // Obtener el costo de la arista entre dos vertices
    W ObtenerCosto(int origen, int destino);
    //Dijkstra
    vector<vector<unsigned long>> Dijkstra(int inicio);
    // Recorrido en anchura
    void recorridoBFS(T vertice);
    // Vaciar Grafo
    void vaciarGrafo();
    
};
#include "NodoGeneral.hxx"
#endif
