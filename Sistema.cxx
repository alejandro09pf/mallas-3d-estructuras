#include "Sistema.h"
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>  
#include <cmath> 
#include <iomanip>
#include <set> 
using namespace std;

Sistema::Sistema(){

};
//
vector<Objeto>Sistema::getObjetos(){
    return(objetos);
}
// Cargar Archivo con Objeto
void Sistema::CargarObjeto(string nomArchivo){
    Objeto o;
    ifstream lectura;
    string aux;
    int aux2;
    string nomObjeto;
    int cantPuntos;
    double x, y, z;
    // Abrimos Archivo
    lectura.open(nomArchivo);
    // Evaluamos Error Apertura
    if (lectura.fail()) {
        cout << "El archivo " << nomArchivo << " no existe o es ilegible" << endl;
        return;
    }
    // Ingresamos primeros valores
    getline(lectura, nomObjeto);
    // Buscar si el Objeto ya está en memoria:
    for (int i = 0; i < objetos.size(); i++) {
        if (objetos[i].getNombre() == nomObjeto) {
            cout << "El objeto " << nomObjeto << " ya ha sido cargado en memoria" << endl;
            return;
        }
    }
    getline(lectura, aux);
    cantPuntos = stoi(aux); // Convierto en int la cant de puntos y la guardo en la variable
    // Guardamos Nombre y CantPuntos
    o.setNombre(nomObjeto);
    o.setCantidadPuntos(cantPuntos);
    // Leer Coordenadas
    int puntosLeidos = 0;
    while (puntosLeidos < cantPuntos && getline(lectura, aux)) {
        istringstream stream(aux);
        while (stream >> x >> y >> z && puntosLeidos < cantPuntos) {
            o.setCoordenadas(x, y, z);
            puntosLeidos++;
        }
    }
    // Leer Caras
    int punto;
    while (getline(lectura, aux) && aux != "-1") {
        istringstream stream(aux);
        int cantidadVertices;
        stream >> cantidadVertices;
        // Crear un vector para almacenar los índices de los puntos que forman una cara
        vector<int> caraPuntos;
        for (int i = 0; i < cantidadVertices; i++) {
            if (stream >> punto) {
                caraPuntos.push_back(punto);
            }
        }
        // Crear un objeto Cara y agregarlo al objeto o
        o.setCaras(caraPuntos);
    }
    o.calcCentroide();
    objetos.push_back(o);
    lectura.close();
    cout << "El objeto " << nomObjeto << " ha sido cargado exitosamente desde el archivo " << nomArchivo << endl;
}
// listado
void Sistema::Listado(){
    vector<Objeto>::iterator it;
    Objeto o;
    if(objetos.size()==0){
        cout<<"Ningun objeto ha sido cargado en memoria"<<endl;
    }
    else{
        cout<<"Hay "<< objetos.size()<<" en memoria"<<endl;
        for(it=objetos.begin();it!=objetos.end();it++){
            o=*it;
            cout<<o.getNombre()<<" contiene "<< o.getCantPuntos()<<" vertices, "<<o.getCantPuntos()+o.getCaras().size()-2<< " aristas, "<<"y "<< o.getCaras().size()<<" caras."<<endl;
        }
    }
}
// envolvente nombre_objeto
bool Sistema::EnvolventeObjeto(string nomObj){
    Objeto o;
    Objeto envolventeO;
    string nomEnvO;
    vector<Objeto>::iterator it;
    bool confirmo=false;
    for(it=objetos.begin();it!=objetos.end();it++){
        if(it->getNombre()==nomObj){
            o=*it;
            confirmo=true;
            break;
        }
    }
    if(confirmo==false){
        cout << "El Objeto " <<nomObj<<" no ha sido cargado en memoria"<<endl;
        return false;
    }
    vector<double>pMin=o.PMIN();
    vector<double>pMax=o.PMAX();
    nomEnvO="env_"+nomObj;
    envolventeO.setNombre(nomEnvO);
    envolventeO.setCantidadPuntos(8);
    // Guardar coordenadas
    //Punto 1
    envolventeO.setCoordenadas(pMin[0],pMin[1],pMin[2]);
    //Punto 2
    envolventeO.setCoordenadas(pMin[0],pMin[1],pMax[2]);
    //Punto 3
    envolventeO.setCoordenadas(pMax[0],pMin[1],pMax[2]);
    //Punto 4
    envolventeO.setCoordenadas(pMax[0],pMin[1],pMin[2]);
    //Punto 5
    envolventeO.setCoordenadas(pMax[0],pMax[1],pMin[2]);
    // Punto 6
    envolventeO.setCoordenadas(pMin[0],pMax[1],pMin[2]);
    //Punto 7
    envolventeO.setCoordenadas(pMin[0],pMax[1],pMax[2]);
    //Punto 8
    envolventeO.setCoordenadas(pMax[0],pMax[1],pMax[2]);

    // Guardar Caras
    vector<int>pxp;
    // Cara 1
    pxp.push_back(0);
    pxp.push_back(1);
    pxp.push_back(2);
    pxp.push_back(3);
    envolventeO.setCaras(pxp);
    //
    pxp.clear();
    // Cara 2
    pxp.push_back(1);
    pxp.push_back(2);
    pxp.push_back(7);
    pxp.push_back(6);
    envolventeO.setCaras(pxp);
    //
    pxp.clear();
    // Cara 3
    pxp.push_back(1);
    pxp.push_back(0);
    pxp.push_back(5);
    pxp.push_back(6);
    envolventeO.setCaras(pxp);
    //
    pxp.clear();
    // Cara 4
    pxp.push_back(6);
    pxp.push_back(7);
    pxp.push_back(4);
    pxp.push_back(5);
    envolventeO.setCaras(pxp);
    //
    pxp.clear();
    // Cara 5
    pxp.push_back(2);
    pxp.push_back(3);
    pxp.push_back(4);
    pxp.push_back(7);
    envolventeO.setCaras(pxp);
    //
    pxp.clear();
    // Cara 6
    pxp.push_back(3);
    pxp.push_back(4);
    pxp.push_back(5);
    pxp.push_back(0);
    envolventeO.setCaras(pxp);
    //
    pxp.clear();
    // Guardar en lista Objetos en Memoria
    objetos.push_back(envolventeO);
    cout<<"La caja envolvente del objeto "<< nomObj <<" se ha generado con el nombre "<<nomEnvO<<" y se ha agredado a los objetos en memoria"<<endl;
    return true;
}
// comando envolvente
void Sistema::Envolvente(){
    Objeto o;
    Coordenada c;
    vector<Objeto>::iterator it;
    vector<Coordenada>coordPMax;
    vector<Coordenada>coordPMin;
    vector<double> aux;
    if(objetos.empty()){
        cout<<"Ningun objeto ha sido cargado en memoria"<<endl;
        return;
    }
    // Guardo todos los PMAX de Cada objeto en cada casilla del vector coordPMAX
    for(it=objetos.begin();it!=objetos.end();it++){
        o=*it;
        aux=o.PMAX();
        c.setX(aux[0]);
        c.setY(aux[1]);
        c.setZ(aux[2]);
        coordPMax.push_back(c);
    }
    aux.clear();
    // Guardo todos los PMIN de Cada objeto en cada casilla del vector coordPMAX
    for(it=objetos.begin();it!=objetos.end();it++){
        o=*it;
        aux=o.PMIN();
        c.setX(aux[0]);
        c.setY(aux[1]);
        c.setZ(aux[2]);
        coordPMin.push_back(c);
    }
    // Obtengo el PMAX Y PMIN de todos los Objetos
    vector<double>pMin=PMINGeneral(coordPMin);
    vector<double>pMax=PMAXGeneral(coordPMax);
    // Guardo valores en Memoria
    Objeto envGlobal;
    envGlobal.setNombre("env_global");
    envGlobal.setCantidadPuntos(8);
    // Guardar coordenadas
    //Punto 1
    envGlobal.setCoordenadas(pMin[0],pMin[1],pMin[2]);
    //Punto 2
    envGlobal.setCoordenadas(pMin[0],pMin[1],pMax[2]);
    //Punto 3
    envGlobal.setCoordenadas(pMax[0],pMin[1],pMax[2]);
    //Punto 4
    envGlobal.setCoordenadas(pMax[0],pMin[1],pMin[2]);
    //Punto 5
    envGlobal.setCoordenadas(pMax[0],pMax[1],pMin[2]);
    // Punto 6
    envGlobal.setCoordenadas(pMin[0],pMax[1],pMin[2]);
    //Punto 7
    envGlobal.setCoordenadas(pMin[0],pMax[1],pMax[2]);
    //Punto 8
    envGlobal.setCoordenadas(pMax[0],pMax[1],pMax[2]);

    // Guardar Caras
    vector<int>pxp;
    // Cara 1
    pxp.push_back(0);
    pxp.push_back(1);
    pxp.push_back(2);
    pxp.push_back(3);
    envGlobal.setCaras(pxp);
    //
    pxp.clear();
    // Cara 2
    pxp.push_back(1);
    pxp.push_back(2);
    pxp.push_back(7);
    pxp.push_back(6);
    envGlobal.setCaras(pxp);
    //
    pxp.clear();
    // Cara 3
    pxp.push_back(1);
    pxp.push_back(0);
    pxp.push_back(5);
    pxp.push_back(6);
    envGlobal.setCaras(pxp);
    //
    pxp.clear();
    // Cara 4
    pxp.push_back(6);
    pxp.push_back(7);
    pxp.push_back(4);
    pxp.push_back(5);
    envGlobal.setCaras(pxp);
    //
    pxp.clear();
    // Cara 5
    pxp.push_back(2);
    pxp.push_back(3);
    pxp.push_back(4);
    pxp.push_back(7);
    envGlobal.setCaras(pxp);
    //
    pxp.clear();
    // Cara 6
    pxp.push_back(3);
    pxp.push_back(4);
    pxp.push_back(5);
    pxp.push_back(0);
    envGlobal.setCaras(pxp);
    //
    pxp.clear();

    // Guardar en lista Objetos en Memoria
    objetos.push_back(envGlobal); 
    cout<<" La caja envolvente de los objetos en memoria se ha generado con el nombre env_global y se ha agregado a los objetos en memoria"<<endl;
}

// comando descargar
void Sistema::Descargar(string nomO){
    Objeto o;
    vector<Objeto>::iterator it;
    bool confirmo=false;
    for (int i=0; i < objetos.size(); i++){
        o=objetos[i];
        if(o.getNombre()==nomO){
            objetos.erase(objetos.begin()+i);
            confirmo=true;
            break;
        }
    }
    if(confirmo==false){
        cout<<"El objeto "<< nomO<< " no ha sido cargado en memoria"<<endl;
        return;
    }
    else{
        cout<<"El objeto "<< nomO<< " ha sido eliminado de memoria"<<endl;
    }
}
// comando guardar objeto en archivo
void Sistema::GuardarObjArchivo(string nomO, string nomA){
    ofstream escritura;
    Objeto o;
    bool confirmo=false;
    for (int i=0; i < objetos.size(); i++){
        if (objetos[i].getNombre()==nomO){
            o=objetos[i];
            confirmo=true;
            break;
        }
    }
    if(confirmo==false){
        cout<<"El objeto "<< nomO<< " no ha sido cargado en memoria"<<endl;
        return;
    }
    else{
        cout<<"La informacion del objeto "<< nomO<< " ha sido guardada exitosamente en el archivo "<<nomA<<endl;
        escritura.open(nomA);
        if(escritura.fail()){
            cout << "El archivo " <<nomA<<" no abre :("<<endl;
            return;
        }
        //Proceso Escritura
        escritura<<o.getNombre()<<endl;
        escritura<<o.getCantPuntos()<<endl;
        vector<Coordenada>coord = o.getCoordenadas();
        // Escritura de Coordenadas
        for(int i=0;i<coord.size();i++){
            escritura << coord[i].getX()<<" "<<coord[i].getY()<<" "<< coord[i].getZ()<<endl;
        }
        // Escritura de Caras
        vector<Cara>caras = o.getCaras();
        for(int i=0;i<caras.size();i++){
            escritura << caras[i].getNumPuntos()<<" ";
            for(int j=0; j<caras[i].getNumPuntos();j++){
                escritura<<caras[i].getPuntosXCara()[j]<<" ";
            }
            escritura<<endl;
        }
        escritura<<-1;
        escritura.close();
    }
}
// Metodos Auxiliares
// PMIN General
vector<double> Sistema::PMINGeneral(vector<Coordenada> pminCoord) {
    vector<Coordenada>::iterator it;
    vector<double> pMin;

    // Inicializar con los valores de la primera coordenada
    double tempX = pminCoord[0].getX();
    double tempY = pminCoord[0].getY();
    double tempZ = pminCoord[0].getZ();

    // Iterar sobre las coordenadas para encontrar las mínimas
    for (it = pminCoord.begin(); it != pminCoord.end(); it++) {
        if (tempX > it->getX()) {
            tempX = it->getX();
        }
        if (tempY > it->getY()) {
            tempY = it->getY();
        }
        if (tempZ > it->getZ()) {
            tempZ = it->getZ();
        }
    }

    pMin.push_back(tempX);
    pMin.push_back(tempY);
    pMin.push_back(tempZ);
    return pMin;
}
// PMAX General
vector<double> Sistema::PMAXGeneral(vector<Coordenada> pmaxCoord) {
    vector<Coordenada>::iterator it;
    vector<double> pMax;

    // Inicializar con los valores de la primera coordenada
    double tempX = pmaxCoord[0].getX();
    double tempY = pmaxCoord[0].getY();
    double tempZ = pmaxCoord[0].getZ();

    // Iterar sobre las coordenadas para encontrar las máximas
    for (it = pmaxCoord.begin(); it != pmaxCoord.end(); it++) {
        if (tempX < it->getX()) {
            tempX = it->getX();
        }
        if (tempY < it->getY()) {
            tempY = it->getY();
        }
        if (tempZ < it->getZ()) {
            tempZ = it->getZ();
        }
    }

    pMax.push_back(tempX);
    pMax.push_back(tempY);
    pMax.push_back(tempZ);
    return pMax;
}
// Metodos Segunda Entrega
// 1). Crear Todos los Objetos en memoria como Árbol Menos Envolventes
void Sistema::InsertarTodosObjsenArb() {
    // Revisar si ya hay Árboles en memoria
    Objeto o;
    ArbolKD arbolKD;
    vector<Coordenada> coords;

    // Si no hay árboles en memoria, crear todos los árboles
    if (arbObjetos.size() == 0) {
        for (int i = 0; i < objetos.size(); i++) {
            o = objetos[i];
            if (o.getNombre().substr(0, 3) == "env") {
                continue; 
            }
            coords = o.getCoordenadas();
            arbolKD.setNombre(o.getNombre());

            for (int j = 0; j < coords.size(); j++) {
                arbolKD.insertar(coords[j]);
            }

            arbObjetos.push_back(arbolKD);
            arbolKD.vaciarArbol();  
        }
        // Alineamos Vectores
        vector<Objeto> objetosConArbol;
        vector<Objeto> objetosEnvolventes;

        // Separar objetos con árboles y envolventes
        for (int i = 0; i < objetos.size(); i++) {
            if (objetos[i].getNombre().substr(0, 3) == "env") {
                objetosEnvolventes.push_back(objetos[i]);
            } else {
                objetosConArbol.push_back(objetos[i]);
            }
        }

        // Concatenar los objetos con árboles y envolventes, asegurando que los primeros estén alineados con arbObjetos
        objetos = objetosConArbol; 
        objetos.insert(objetos.end(), objetosEnvolventes.begin(), objetosEnvolventes.end());

    } else {
        // Reorganizar el Vector de Objetos para que quede paralelo al vector de Árboles
        set<string> nombresInsertados;
        vector<Objeto> auxO;  
        vector<ArbolKD> nuevosArboles;

        // Buscar los objetos que ya tienen árboles creados y ordenarlos
        for (int i = 0; i < arbObjetos.size(); i++) {
            for (int j = 0; j < objetos.size(); j++) {
                if (arbObjetos[i].getNombre() == objetos[j].getNombre()) {
                    auxO.push_back(objetos[j]);  
                    nombresInsertados.insert(objetos[j].getNombre()); 
                }
            }
        }

        // Añadir los objetos que aún no tienen un árbol, excepto los envolventes
        for (int i = 0; i < objetos.size(); i++) {
            bool yaExiste = (nombresInsertados.find(objetos[i].getNombre()) != nombresInsertados.end());

            // Si no existe y no es un objeto envolvente, crear el árbol para ese objeto
            if (!yaExiste && objetos[i].getNombre().substr(0, 3) != "env") {
                o = objetos[i];
                coords = o.getCoordenadas();
                arbolKD.setNombre(o.getNombre());

                for (int j = 0; j < coords.size(); j++) {
                    arbolKD.insertar(coords[j]);
                }

                // Añadir el nuevo árbol
                nuevosArboles.push_back(arbolKD);
                auxO.push_back(o);  
                nombresInsertados.insert(o.getNombre()); 
                arbolKD.vaciarArbol();
            }
        }

        // Añadir los nuevos árboles al vector de árboles
        for (int i = 0; i < nuevosArboles.size(); i++) {
            arbObjetos.push_back(nuevosArboles[i]);
        }

        // Añadir objetos envolventes al final del vector de objetos
        for (int i = 0; i < objetos.size(); i++) {
            if (objetos[i].getNombre().substr(0, 3) == "env" && 
                nombresInsertados.find(objetos[i].getNombre()) == nombresInsertados.end()) {
                auxO.push_back(objetos[i]);  // Añadir objetos envolventes si no fueron agregados antes
            }
        }

        objetos = auxO;
    }
}

//  Recorrer Vector Arboles
void Sistema::RecorrerArboles(){
    for(int i=0;i<arbObjetos.size();i++){
        cout<<"Arbol "<< i<<endl;
        cout<<arbObjetos[i].getNombre()<<endl;
        arbObjetos[i].inOrden();
        cout<<endl;
    }
}


//2). Vcercanos Objeto específico
void Sistema::VcercanoObj(string nomO, double px, double py, double pz) {
    // Buscar Objeto en lista de Objetos
    InsertarTodosObjsenArb();
    bool verificar = false;
    int ubiObj;
    for (int i = 0; i < objetos.size(); i++) {
        if (nomO == objetos[i].getNombre()) {
            verificar = true;
            ubiObj = i;
            break;
        }
    }
    if (verificar == false) {
        cout << "Objeto no esta en Memoria" << endl;
        return;
    }
    // Llamamos al metodo para que nos retorne la coordenada mas cercana de ese Arbol
    Coordenada coordMasCer =arbObjetos[ubiObj].CMC(px,py,pz);
    double disEu= sqrt(pow(px - coordMasCer.getX(), 2) + 
                        pow(py - coordMasCer.getY(), 2) + 
                        pow(pz - coordMasCer.getZ(), 2));
    // Buscamos a cual es el indice del vertice de mas cercano del Objeto
    Objeto o =objetos[ubiObj];
    vector<Coordenada>coordObj= o.getCoordenadas();
    int ubiIndice;
    for(int i=0;i<coordObj.size();i++){
        if(coordObj[i]==coordMasCer){
            ubiIndice=i;
            break;
        }
    }
    // Mostrar la coordenada más cercana
    cout << "El vertice " << ubiIndice << " (" 
         << coordMasCer.getX() << "," 
         << coordMasCer.getY() << "," 
         << coordMasCer.getZ() << "), "
         << "del objeto " << nomO << " es el mas cercano al punto (" 
         << px << "," << py << "," << pz << ") "
         << "a una distancia " << disEu << endl;
}
//3). VCercanos Todos los Objetos
void Sistema::VCercanoTodosObj(double px, double py, double pz) {
    if(objetos.size()==0){
        cout<<"No hay objetos en memoria para poder calcular el valor cercano"<<endl;
        return;
    }
    InsertarTodosObjsenArb();
    vector<Coordenada>coordsMasCercanas;
    // Recorremos el Vector de Arboles y cada uno le extraemos su Coordenada mas cercana
    for(int i=0;i<arbObjetos.size();i++){
        coordsMasCercanas.push_back(arbObjetos[i].CMC(px,py,pz));
    }
    // Sacamos la Distancia Euclidiana de Cada Coordenada
    vector<double> disEu(coordsMasCercanas.size());

    // Calcular la distancia euclidiana
    for (int i = 0; i < coordsMasCercanas.size(); i++) {
        disEu[i] = sqrt(pow(px - coordsMasCercanas[i].getX(), 2) + 
                        pow(py - coordsMasCercanas[i].getY(), 2) + 
                        pow(pz - coordsMasCercanas[i].getZ(), 2));
    }

    // Encontrar la coordenada más cercana
    int ubiCoord = 0;
    double minDisEu = disEu[0];
    for (int i = 1; i < disEu.size(); i++) {
        if (disEu[i] < minDisEu) {
            minDisEu = disEu[i];
            ubiCoord = i;  
        }
    }
    // Buscamos a cual es el indice del vertice de mas cercano del Objeto
    Objeto o =objetos[ubiCoord];
    vector<Coordenada>coordObj= o.getCoordenadas();
    int ubiIndice;
    for(int i=0;i<coordObj.size();i++){
        if(coordObj[i]==coordsMasCercanas[ubiCoord]){
            ubiIndice=i;
            break;
        }
    }
    
    // Mostrar la coordenada más cercana
    cout << "El vertice " << ubiIndice << " (" 
         << coordsMasCercanas[ubiCoord].getX() << "," 
         << coordsMasCercanas[ubiCoord].getY() << "," 
         <<  coordsMasCercanas[ubiCoord].getZ() << ") "
         << "del Objeto " << objetos[ubiCoord].getNombre() 
         << " es el mas cercano al punto (" << px << "," << py << "," << pz 
         << ") a una distancia de " << minDisEu << endl;
}
//4). VCercanosCaja
void Sistema::VCeracanosCaja(string nomO) {
    // Buscar que la Envolvente esté creada
    bool exisObj=true;
    bool verificar = false;
    int ubiObjEnv = -1;
    for (int i = 0; i < objetos.size(); i++) {
        if (objetos[i].getNombre() == "env_" + nomO) {
            verificar = true;
            ubiObjEnv = i;
            break;
        }
    }
    if (!verificar) {
        exisObj=EnvolventeObjeto(nomO);
        if(exisObj==false) return;
    }
    InsertarTodosObjsenArb();
    // Actualizar Indice de la Ubi de la Envolvente
    for (int i = 0; i < objetos.size(); i++) {
        if (objetos[i].getNombre() == "env_" + nomO) {
            verificar = true;
            ubiObjEnv = i;
            break;
        }
    }
    // Actualizo Indice de la Ubi del Objeto
    verificar = false;
    int ubiObj = -1;
    for (int i = 0; i < objetos.size(); i++) {
        if (objetos[i].getNombre() == nomO) {
            verificar = true;
            ubiObj = i;
            break;
        }
    }
    if (!verificar) {
        cout << "El objeto no esta en memoria" << endl;
        return;
    }
    Objeto env = objetos[ubiObjEnv];
    vector<Coordenada> coordEnv = env.getCoordenadas();
    vector<Coordenada> coordsMasCercanas(coordEnv.size());
    vector<double> disEu(coordEnv.size());
    cout << "Los vertices del objeto " << nomO << " mas cercanos a las esquinas de su caja envolvente son:" << endl;
    cout << "Esquina" << setw(20) << "Vertice" << setw(20) << "Distancia" << endl;
    // Recorremos Vector de Coordenadas de la Envolvente del Objeto y le encontramos a cada esquina su coordenada más cercana
    for (int i = 0; i < coordEnv.size(); i++) {
        coordsMasCercanas[i] = arbObjetos[ubiObj].CMC(coordEnv[i].getX(), coordEnv[i].getY(), coordEnv[i].getZ());

        // Calculo de la distancia Euclidiana de cada coordenada más cercana a cada esquina
        disEu[i] = sqrt(pow(coordEnv[i].getX() - coordsMasCercanas[i].getX(), 2) +
                        pow(coordEnv[i].getY() - coordsMasCercanas[i].getY(), 2) +
                        pow(coordEnv[i].getZ() - coordsMasCercanas[i].getZ(), 2));

        // Buscamos el índice del vértice más cercano del Objeto
        Objeto o = objetos[ubiObj];
        vector<Coordenada> coordObj = o.getCoordenadas();
        int ubiIndice = -1;
        for (int j = 0; j < coordObj.size(); j++) {
            if (coordObj[j] == coordsMasCercanas[i]) {
                ubiIndice = j;
                break;
            }
        }

        // Impresión
        cout << i + 1 << " (" << coordEnv[i].getX() << ", " << coordEnv[i].getY() << ", " << coordEnv[i].getZ() << ")"
             << setw(10) << ubiIndice << " (" << coordsMasCercanas[i].getX() << ", "
             << coordsMasCercanas[i].getY() << ", " << coordsMasCercanas[i].getZ() << ")"
             << setw(10) << disEu[i] << endl;
    }
}
// Metodos Tercera Entrega
//  Recorrer Vector Grafos
void Sistema::RecorrerGrafos(){
    Coordenada c1;
    c1.setX(0);
    c1.setY(0);
    c1.setY(0);
    for(int i=0;i<grafoObjetos.size();i++){
        cout<<"Grafo "<< i<<endl;
        cout<<grafoObjetos[i].getNombre()<<endl;
        grafoObjetos[i].recorridoBFS(c1);
        cout<<endl;
    }
}
// 1). Instertar Objetos en Memoria como Grafo
void Sistema::InsertarTodosObjsenGrafo() {
    NodoGeneral<Coordenada, double> grafo;
    Objeto o;
    vector<Coordenada> c;
    vector<Cara> caras;
    vector<int> pXc;
    // Si no hay Grafos en memoria
    if (grafoObjetos.empty()) {
        for (int i = 0; i < objetos.size(); i++) {
            o = objetos[i];
            c = o.getCoordenadas();
            caras = o.getCaras();

            grafo.setNombre(o.getNombre());

            for (int j = 0; j < c.size(); j++) {
                grafo.insertarVert(c[j]);
            }

            for (int j = 0; j < caras.size(); j++) {
                pXc = caras[j].getPuntosXCara();
                for (int k = 0; k < pXc.size(); k++) {
                    for (int l = k + 1; l < pXc.size(); l++) {
                        Coordenada origen = c[pXc[k]];
                        Coordenada destino = c[pXc[l]];
                        double distancia = sqrt(
                            pow(origen.getX() - destino.getX(), 2) +
                            pow(origen.getY() - destino.getY(), 2) +
                            pow(origen.getZ() - destino.getZ(), 2)
                        );
                        grafo.insertarArista(origen, destino, distancia);
                        grafo.insertarArista(destino, origen, distancia);
                    }
                }
            }

            grafoObjetos.push_back(grafo);
            grafo.vaciarGrafo();
        }

        vector<Objeto> objetosConGrafo, objetosEnvolventes;

        for (int i = 0; i < objetos.size(); i++) {
            if (objetos[i].getNombre().substr(0, 3) == "env") {
                objetosEnvolventes.push_back(objetos[i]);
            } else {
                objetosConGrafo.push_back(objetos[i]);
            }
        }

        objetos = objetosConGrafo;
        objetos.insert(objetos.end(), objetosEnvolventes.begin(), objetosEnvolventes.end());
    } else { // Si hay grafos en memoria
        set<string> nombresInsertados;
        vector<Objeto> auxO;
        vector<NodoGeneral<Coordenada, double>> nuevosGrafos;

        for (int i = 0; i < grafoObjetos.size(); i++) {
            for (int j = 0; j < objetos.size(); j++) {
                if (grafoObjetos[i].getNombre() == objetos[j].getNombre()) {
                    auxO.push_back(objetos[j]);
                    nombresInsertados.insert(objetos[j].getNombre());
                }
            }
        }

        for (int i = 0; i < objetos.size(); i++) {
            if (nombresInsertados.find(objetos[i].getNombre()) == nombresInsertados.end()) {
                o = objetos[i];
                c = o.getCoordenadas();
                caras = o.getCaras();
                grafo.setNombre(o.getNombre());

                for (int j = 0; j < c.size(); j++) {
                    grafo.insertarVert(c[j]);
                }

                for (int j = 0; j < caras.size(); j++) {
                    pXc = caras[j].getPuntosXCara();
                    for (int k = 0; k < pXc.size(); k++) {
                        for (int l = k + 1; l < pXc.size(); l++) {
                            Coordenada origen = c[pXc[k]];
                            Coordenada destino = c[pXc[l]];
                            double distancia = sqrt(
                                pow(origen.getX() - destino.getX(), 2) +
                                pow(origen.getY() - destino.getY(), 2) +
                                pow(origen.getZ() - destino.getZ(), 2)
                            );
                            grafo.insertarArista(origen, destino, distancia);
                            grafo.insertarArista(destino, origen, distancia);
                        }
                    }
                }

                nuevosGrafos.push_back(grafo);
                auxO.push_back(o);
                nombresInsertados.insert(o.getNombre());
                grafo.vaciarGrafo();
            }
        }

        grafoObjetos.insert(grafoObjetos.end(), nuevosGrafos.begin(), nuevosGrafos.end());

        for (int i = 0; i < objetos.size(); i++) {
            if (objetos[i].getNombre().substr(0, 3) == "env" &&
                nombresInsertados.find(objetos[i].getNombre()) == nombresInsertados.end()) {
                auxO.push_back(objetos[i]);
                nombresInsertados.insert(objetos[i].getNombre());
            }
        }

        objetos = auxO;
    }
}

// 2). Ruta corta entre 2 Nodos
void Sistema::rutaCorta(int inicio, int fin, string nomO) {
    // Verificar que los índices sean diferentes
    if (inicio == fin) {
        cout << "Indices iguales. No hay ruta." << endl;
        return;
    }
    // Insertar todos los objetos como grafos (si no están ya en memoria)
    InsertarTodosObjsenGrafo();

    bool confirm = false;
    int ubiObj = -1;

    // Buscar que el objeto esté en memoria
    for (int i = 0; i < objetos.size(); i++) {
        if (objetos[i].getNombre() == nomO) {
            ubiObj = i;
            confirm = true;
            break;
        }
    }

    if (!confirm) {
        cout << "Objeto no está en memoria." << endl;
        return;
    }

    //Verificar que los indices si esten en el objeto
    if(inicio>grafoObjetos[ubiObj].cantVert() || fin>grafoObjetos[ubiObj].cantVert() || inicio<0 || fin<0 ){
        cout<<"No existen algunos de los indices ingresados"<<endl;
    }

    // Recorrido de Dijkstra desde el nodo de inicio
    vector<vector<unsigned long>> dijkstra = grafoObjetos[ubiObj].Dijkstra(inicio);
    vector<unsigned long> recorrido;

    // Buscar el recorrido hasta el nodo final
    for (int i = 0; i < grafoObjetos[ubiObj].cantVert(); i++) {
        if (!dijkstra[i].empty() && dijkstra[i].back() == fin) {
            recorrido = dijkstra[i];
            break;
        }
    }

    if (recorrido.empty()) {
        cout << "No existe un camino entre los vértices " 
             << inicio << " y " << fin << " en el objeto " << nomO << "." << endl;
        return;
    }

    // Impresión del recorrido
    cout << "La ruta más corta que conecta los vértices "
         << grafoObjetos[ubiObj].ObtenerVertice(inicio) << " y "
         << grafoObjetos[ubiObj].ObtenerVertice(fin) << " del objeto " << nomO
         << " pasa por: ";

    Coordenada coord, coord1;
    double valorDis = 0.0;

    for (int i = 0; i < recorrido.size(); i++) {
        coord = grafoObjetos[ubiObj].ObtenerVertice(recorrido[i]);
        cout << coord << " ";

        if (i < recorrido.size() - 1) {
            coord1 = grafoObjetos[ubiObj].ObtenerVertice(recorrido[i + 1]);
            valorDis += grafoObjetos[ubiObj].ObtenerCosto(recorrido[i], recorrido[i + 1]);
        }
    }

    cout << ", con una longitud de valor distancia de: " << valorDis << endl;

    // Calcular la distancia euclidiana
    double disEu = sqrt(
        pow(grafoObjetos[ubiObj].ObtenerVertice(inicio).getX() - grafoObjetos[ubiObj].ObtenerVertice(fin).getX(), 2) +
        pow(grafoObjetos[ubiObj].ObtenerVertice(inicio).getY() - grafoObjetos[ubiObj].ObtenerVertice(fin).getY(), 2) +
        pow(grafoObjetos[ubiObj].ObtenerVertice(inicio).getZ() - grafoObjetos[ubiObj].ObtenerVertice(fin).getZ(), 2)
    );

    cout << "La distancia euclidiana entre el vértice de inicio y el vértice final es: " << disEu << endl;
}
// 3). Ruta corta entre 1 Nodo y el Centroide
void Sistema::rutaCortaCentro(int inicio, string nomO){
    InsertarTodosObjsenGrafo();

    bool confirm = false;
    int ubiObj = -1;
    // Buscar que el objeto esté en memoria
    for (int i = 0; i < objetos.size(); i++) {
        if (objetos[i].getNombre() == nomO) {
            ubiObj = i;
            confirm = true;
            break;
        }
    }
    if (!confirm) {
        cout << "Objeto no está en memoria." << endl;
        return;
    }
    // Revisamos si esta el Centroide en el grafo
    Objeto o = objetos[ubiObj];
    Coordenada centroide = o.getCentroide();
    NodoGeneral<Coordenada, double> grafo = grafoObjetos[ubiObj];
    Coordenada coordMasCerc;
    double disEu;
    // Recorrer Grafo para saber si el centroide ya esta en el grafo
    if(grafo.buscarVert(centroide)== -1){
        coordMasCerc = VcercanoObje(nomO, centroide.getX(), centroide.getY(), centroide.getZ());
        disEu = sqrt(pow(centroide.getX()-coordMasCerc.getX(), 2) +
                        pow(centroide.getY()-coordMasCerc.getY(), 2) +
                        pow(centroide.getZ()-coordMasCerc.getZ(), 2));
        grafo.insertarVert(centroide);
        grafo.insertarArista(centroide,coordMasCerc,disEu);
        grafo.insertarArista(coordMasCerc,centroide,disEu);        
        grafoObjetos[ubiObj]=grafo;
    }
    // Buscamos Indices
    int fin = grafoObjetos[ubiObj].buscarVert(centroide);
    // Llamamos Funcion ruta corta
    rutaCorta(inicio,fin,nomO);
}

//). Vcercanos Objeto específico
Coordenada Sistema::VcercanoObje(string nomO, double px, double py, double pz) {
    // Buscar Objeto en lista de Objetos
    InsertarTodosObjsenArb();
    bool verificar = false;
    int ubiObj;
    for (int i = 0; i < objetos.size(); i++) {
        if (nomO == objetos[i].getNombre()) {
            verificar = true;
            ubiObj = i;
            break;
        }
    }
    if (verificar == false) {
        cout << "Objeto no esta en Memoria" << endl;
        return{};
    }
    // Llamamos al metodo para que nos retorne la coordenada mas cercana de ese Arbol
    Coordenada coordMasCer =arbObjetos[ubiObj].CMC(px,py,pz);
    return coordMasCer;
}












