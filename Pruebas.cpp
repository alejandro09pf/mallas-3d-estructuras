#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "Sistema.h"

using namespace std;

int main(){
    Sistema s;
    s.CargarObjeto("ejemplo1.txt");
    s.CargarObjeto("ejemplo2.txt");
    s.EnvolventeObjeto("Mesh_0");
    //s.EnvolventeObjeto("Mesh_1");
    s.CargarObjeto("ejemplo3.txt");
    //s.EnvolventeObjeto("Mesh_2");
    s.Listado();
    //s.InsertarTodosObjsenGrafo();
    //s.RecorrerGrafos();
    s.rutaCorta(0,3,"Mesh_0");
    s.rutaCorta(0,3,"Mesh_2");
    s.rutaCortaCentro(0,"Mesh_1");
    s.Listado();
    s.VcercanoObj("Mesh_2",20,20,30);
    s.Listado();
    s.VCercanoTodosObj(20,20,30);
    s.Listado();
    s.VCeracanosCaja("Mesh_2");
    s.Listado();
    s.rutaCorta(0,3,"env_Mesh_2");
    s.Listado();
    s.GuardarObjArchivo("env_Mesh_2","salida1.txt");
    return 0;
}