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

    Disco miDisco(10000, 1024);
    vector<Archivos> ListaArchivos;

    int Min = 100;
    int Max = 5000;

    // Creacion y asignacion de archivos
    for(int i = 0; i < 10; i++){

        ListaArchivos.push_back(Archivos(Min, Max));

        if(miDisco.asignacionIndexada(ListaArchivos[i])){
            ListaArchivos[i].printweas();
        }else{
            cout << "No hay espacio po, cagamos" << endl;
            ListaArchivos.pop_back();
            break;
        }
    }

    cout << "\n===== DISCO ANTES DEL PITEO =====" << endl;
    miDisco.PrintDiscoPo();

    // Piteo de archivo aleatorio
    if(!ListaArchivos.empty()){

        int victima = rand() % ListaArchivos.size();

        cout << "\nNos vamos a pitear a:" << endl;
        ListaArchivos[victima].printweas();

        if(miDisco.PiteaArchivos(ListaArchivos[victima].getId())){
            ListaArchivos.erase(ListaArchivos.begin() + victima);
            cout << "Archivo piteado exitosamente" << endl;
        }
    }

    cout << "\n===== DISCO DESPUES DEL PITEO =====" << endl;
    miDisco.PrintDiscoPo();

    // Intentamos almacenar otro archivo
    cout << "\n===== NUEVO ARCHIVO =====" << endl;

    ListaArchivos.push_back(Archivos(Min, Max));

    if(miDisco.asignacionIndexada(ListaArchivos.back())){
        ListaArchivos.back().printweas();
    }else{
        cout << "Seguimos sin espacio po" << endl;
        ListaArchivos.pop_back();
    }

    cout << "\n===== ESTADO FINAL DEL DISCO =====" << endl;
    miDisco.PrintDiscoPo();

    return 0;
}