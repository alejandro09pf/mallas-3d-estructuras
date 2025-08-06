#ifndef SISTEMA_H
#define SISTEMA_H
#include <string>
#include <vector>
#include"Objeto.h"
#include "ArbolKD.h"
#include"NodoGeneral.h"
using namespace std;

class Sistema{
    protected:
    vector<Objeto> objetos;
    vector<ArbolKD> arbObjetos;
    vector<NodoGeneral<Coordenada,double>>grafoObjetos;
    public:
    Sistema();
    vector<Objeto> getObjetos();
    // comando cargar nombre_archivo
    void CargarObjeto(string nomArchivo);
    // comando listado
    void Listado();
    // comando envolvente nombre_objeto
    bool EnvolventeObjeto(string nomObj);
    // comando envolvente
    void Envolvente();
    // comando descargar
    void Descargar(string nomO);
    // comando guardar objeto en archivo
    void GuardarObjArchivo(string nomO, string nomA);
    // Metodos Auxiliares:
    // PMIN General
    vector<double>PMINGeneral(vector<Coordenada>pminCoord);
     // PMAX General
    vector<double>PMAXGeneral(vector<Coordenada>pmaxCoord);
    // Metodos Segunda Entrega:
    void InsertarTodosObjsenArb();
    void VcercanoObj(string nomO, double px, double py, double pz);
    void VCercanoTodosObj(double px, double py, double pz);
    void VCeracanosCaja(string nomO);
    // Metodos Pruebas
    void RecorrerArboles();
    void RecorrerGrafos();
    // Metodos Tercera Entre
    void InsertarTodosObjsenGrafo();
    void rutaCorta(int inicio, int fin, string nomO);
    void rutaCortaCentro(int inicio, string nomoO);
    Coordenada VcercanoObje(string nomO, double px, double py, double pz);

};
#endif