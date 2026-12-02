#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

#include "Bloque.h"
#include "Archivos.h"
#include "Disco.h"

int main(){

    srand(time(nullptr));

    Disco miDisco(20000, 1024);
    vector<Archivos> ListaArchivos;

    int Min = 100;
    int Max = 5000;
    int metodo;

    cout << "Seleccione su metodo de asignacion po:" << endl;
    cout << "1.- Contigua" << endl;
    cout << "2.- Enlazada" << endl;
    cout << "3.- Indexada" << endl;
    cin >> metodo;

    if(!cin || metodo < 1 || metodo > 3){
        cout << "Opcion invalida po" << endl;
        return 1;
    }

    // CREACION Y ASIGNACION DE ARCHIVOS

    for(int i = 0; i < 10; i++){

        ListaArchivos.emplace_back(Min, Max);
        bool asignado = false;

        switch(metodo){
            case 1:
                asignado = miDisco.AsignacionContigua(ListaArchivos.back());
                break;
            case 2:
                asignado = miDisco.AsignacionEnlazada(ListaArchivos.back());
                break;
            case 3:
                asignado = miDisco.asignacionIndexada(ListaArchivos.back());
                break;
        }

        if(asignado){
            ListaArchivos.back().printweas();
        }else{
            cout << "No hay espacio po, cagamos" << endl;
            ListaArchivos.pop_back();
            break;
        }
    }

    cout << "\n===== ESTADO DEL DISCO =====" << endl;
    miDisco.PrintDiscoPo();

    // PRUEBAS DE ACCESO LOGICO

    cout << "\n===== ACCESOS ALEATORIOS =====" << endl;

    for(int i = 0; i < 5 && !ListaArchivos.empty(); i++){

        int elegido = rand() % ListaArchivos.size();

        int posicionLogica = rand() % ListaArchivos[elegido].getTamaño();

        cout << "\n===== ACCESO " << i + 1 << " =====" << endl;

        ListaArchivos[elegido].printweas();

        int accesos = -1;

        switch(metodo){
            case 1:
                accesos = miDisco.AccesoContiguo(ListaArchivos[elegido], posicionLogica);
                break;
            case 2:
                accesos = miDisco.AccesoEnlazado(ListaArchivos[elegido], posicionLogica);
                break;
            case 3:
                accesos = miDisco.AccesoIndexado(ListaArchivos[elegido], posicionLogica);
                break;
        }

        if(accesos == -1){
            cout << "Acceso fallido po" << endl;
        }
    }

    return 0;
}