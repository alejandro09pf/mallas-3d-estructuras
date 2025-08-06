#include "NodoGeneral.h"
#include<iostream>
#include <vector>
#include <utility>
#include <limits>
#include <queue>
#include <algorithm>

using namespace std;

template<class T, class W>
NodoGeneral<T,W>::NodoGeneral() {
}

// get Nombre
template<class T, class W>
string NodoGeneral<T,W>::getNombre(){
    return(nomO);
}
// Setter Nombre
template<class T, class W>
void NodoGeneral<T,W>::setNombre(string nom){
    this->nomO=nom;
}

template<class T, class W>
int NodoGeneral<T,W>::cantVert() {
    return vertices.size(); 
}

template<class T, class W>
int NodoGeneral<T,W>::cantArist() {
    int cantA = 0;
    for (int i = 0; i < adjVect.size(); i++) {
        cantA += adjVect[i].size(); 
    }
    return cantA;
}

template<class T, class W>
bool NodoGeneral<T,W>::insertarVert(T vertice) {
    for (int i = 0; i < vertices.size(); i++) {
        if (vertices[i] == vertice) {
            return false;
        }
    }
    vertices.push_back(vertice);
    adjVect.push_back(vector<pair<int, W>>());
    return true;
}


template<class T, class W>
bool NodoGeneral<T, W>::insertarArista(T origen, T destino, W costo) {
    int indiceOrigen = -1;
    int indiceDestino = -1;

    for (int i = 0; i < vertices.size(); i++) {
        if (vertices[i] == origen) {
            indiceOrigen = i;
        }
        if (vertices[i] == destino) {
            indiceDestino = i;
        }
    }

    if (indiceOrigen == -1 || indiceDestino == -1) {
        return false;
    }
    
    typename vector<pair<int, W>>::iterator it;
    for (it = adjVect[indiceOrigen].begin(); it != adjVect[indiceOrigen].end(); it++) {
        if (it->first == indiceDestino) {
            return false;
        }
    }

    adjVect[indiceOrigen].push_back(make_pair(indiceDestino, costo));
    return true;
}


template<class T, class W>
int NodoGeneral<T, W>::buscarVert(T vert) {
    for (int i = 0; i < vertices.size(); i++) {
        if (vertices[i] == vert) {
            return i;
        }
    }
    return -1;  
}

template<class T, class W>
bool NodoGeneral<T, W>::buscarArista(T origen, T destino, W& costo) {
    int indiceOrigen = buscarVert(origen);
    int indiceDestino = buscarVert(destino);

    if (indiceOrigen == -1 || indiceDestino == -1) {
        return false;
    }

    for (int i = 0; i < adjVect[indiceOrigen].size(); i++) {
        if (adjVect[indiceOrigen][i].first == indiceDestino) {
            costo = adjVect[indiceOrigen][i].second;
            return true;
        }
    }

    return false;
}

template<class T, class W>
bool NodoGeneral<T, W>::eliminarVertice(T vertice) {
    int indiceVertice = buscarVert(vertice);

    if (indiceVertice == -1) {
        return false;
    }
    vertices.erase(vertices.begin() + indiceVertice);

    adjVect.erase(adjVect.begin() + indiceVertice);

    for (int i = 0; i < adjVect.size(); i++) {
        for (int j = 0; j < adjVect[i].size(); j++) {
            if (adjVect[i][j].first == indiceVertice) {
                adjVect[i].erase(adjVect[i].begin() + j);
                j--;
            }
        }
        for (int j = 0; j < adjVect[i].size(); j++) {
            if (adjVect[i][j].first > indiceVertice) {
                adjVect[i][j].first--;
            }
        }
    }

    return true;
}


template<class T, class W>
bool NodoGeneral<T, W>::eliminarArista(T origen, T destino) {
    int indiceOrigen = buscarVert(origen);
    int indiceDestino = buscarVert(destino);

    if (indiceOrigen == -1 || indiceDestino == -1) {
        return false;
    }

    for (int i = 0; i < adjVect[indiceOrigen].size(); i++) {
        if (adjVect[indiceOrigen][i].first == indiceDestino) {
            adjVect[indiceOrigen].erase(adjVect[indiceOrigen].begin() + i);
            return true;
        }
    }

    return false;
}

template<class T, class W>
void NodoGeneral<T, W>::recorridoPlano(){
    for(int i=0;i<vertices.size();i++){
        cout<<vertices[i]<<" ";
    }
    cout<<endl;
}

template<class T, class W>
vector<vector<W>> NodoGeneral<T, W>::matrizAdyacencia() {
    W INF = numeric_limits<W>::max();
    vector<vector<W>> matriz(vertices.size(), vector<W>(vertices.size(), INF));
    for (int i = 0; i < vertices.size(); i++) {
        matriz[i][i] = 0;
    }
    for (int i = 0; i < vertices.size(); i++) {
        for (int j = 0; j < adjVect[i].size(); j++) {
            int destino = adjVect[i][j].first;
            W costo = adjVect[i][j].second;
            matriz[i][destino] = costo;
        }
    }
    return matriz;
}

template<class T, class W>
vector<vector<int>> NodoGeneral<T, W>::matrizPredecesores(vector<vector<W>>& matrizAdy) {
    int n = vertices.size();
    vector<vector<int>> matrizPred(n, vector<int>(n, -1));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (matrizAdy[i][j] != numeric_limits<W>::max() && i != j) {
                matrizPred[i][j] = vertices[i];
            }
        }
    }
    
    return matrizPred;
}

template<class T, class W>
void NodoGeneral<T, W>::floidMarshall() {
    vector<vector<W>> matrizAdy = matrizAdyacencia();  
    vector<vector<int>> matrizPrede = matrizPredecesores(matrizAdy);
    int n = vertices.size(); 
    W INF = numeric_limits<W>::max();

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {  
            for (int j = 0; j < n; j++) { 
                if (matrizAdy[i][k] != INF && matrizAdy[k][j] != INF &&
                    matrizAdy[i][k] + matrizAdy[k][j] < matrizAdy[i][j]) {
                    
                    matrizAdy[i][j] = matrizAdy[i][k] + matrizAdy[k][j];
                    matrizPrede[i][j] = matrizPrede[k][j]; 
                }
            }
        }
    }

    cout << "Matriz de distancias mínimas:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (matrizAdy[i][j] == INF)
                cout << "INF ";
            else
                cout << matrizAdy[i][j] << " ";
        }
        cout << endl;
    }

    cout << "Matriz de predecesores:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << matrizPrede[i][j] << " ";
        }
        cout << endl;
    }
}

template<class T, class W>
T& NodoGeneral<T, W>::ObtenerVertice(int indice) {
    if (indice >= 0 && indice < vertices.size()) {
        return vertices[indice];
    } else {
        throw out_of_range("Índice fuera de rango en obtenerVertice"); // Utilizamos esta excepción para indicar que el vértice esta fuera del rango y con eso se deja de ejecutar el método
    }
}

template<class T, class W>
W NodoGeneral<T, W>::ObtenerCosto(int origen, int destino) {
    if (origen < 0 || origen >= adjVect.size() || destino < 0 || destino >= adjVect.size()) {
        throw out_of_range("Indice de vertice fuera de rango en ObtenerCosto"); // Utilizamos esta excepción para indicar que el vértice esta fuera del rango y con eso se deja de ejecutar el método
    }
    for (const pair<int, W>& arista : adjVect[origen]) {
        if (arista.first == destino) {
            return arista.second;
        }
    }
    throw runtime_error("Arista no encontrada en ObtenerCosto"); // Utilizamos esta excepción para indicar que la Arista no fué encontrada y gracias a esto se deja de ejecutar el método
}


template<class T, class W>
vector<vector<unsigned long>> NodoGeneral<T, W>::Dijkstra(int inicio) {
    int n = vertices.size();
    W INF = numeric_limits<W>::max();
    
    vector<W> distancias(n, INF);
    vector<bool> procesado(n, false);
    vector<int> predecesor(n, -1);
    
    if (inicio < 0 || inicio >= n) {
        cout << "El vertice de inicio no es valido." << endl;
        return {};
    }

    distancias[inicio] = 0;

    for (int i = 0; i < n; i++) {
        int u = -1;
        W distanciaMinima = INF;

        for (int j = 0; j < n; j++) {
            if (!procesado[j] && distancias[j] < distanciaMinima) {
                distanciaMinima = distancias[j];
                u = j;
            }
        }

        if (u == -1) break;

        procesado[u] = true;

        for (int j = 0; j < adjVect[u].size(); j++) {
            int v = adjVect[u][j].first;
            W peso = adjVect[u][j].second;

            if (!procesado[v] && distancias[u] + peso < distancias[v]) {
                distancias[v] = distancias[u] + peso;
                predecesor[v] = u;
            }
        }
    }
    vector<vector<unsigned long>> resultados(n);

    for (int i = 0; i < n; i++) {
        if (distancias[i] != INF) { 
            int v = i;
            while (v != -1) {
                resultados[i].push_back(v); 
                v = predecesor[v];
            }
            reverse(resultados[i].begin(), resultados[i].end());
        }
    }
    return resultados;
}

template<class T, class W>
void NodoGeneral<T, W>::recorridoBFS(T vertice) {
    int indiceInicial = buscarVert(vertice);
    if (indiceInicial == -1) {
        return; // Si el vértice no existe, termina la función
    }

    // Crea un vector para almacenar los nodos visitados
    vector<bool> visitado(vertices.size(), false);
    queue<int> cola; // Cola para gestionar el recorrido

    // Marca el vértice inicial como visitado y lo encola
    visitado[indiceInicial] = true;
    cola.push(indiceInicial);

    while (!cola.empty()) {
        int indiceActual = cola.front();
        cola.pop();
        
        // Imprime el vértice actual
        cout << vertices[indiceActual] << " ";

        // Recorre todos los vértices adyacentes al actual
        for (size_t i = 0; i < adjVect[indiceActual].size(); i++) {
            int indiceVecino = adjVect[indiceActual][i].first;
            if (!visitado[indiceVecino]) {
                // Marca el vecino como visitado y lo encola
                visitado[indiceVecino] = true;
                cola.push(indiceVecino);
            }
        }
    }
    cout << endl;
}

template<class T, class W>
void NodoGeneral<T, W>::vaciarGrafo() {
    nomO = "";
    vertices.clear();
    adjVect.clear();
}













