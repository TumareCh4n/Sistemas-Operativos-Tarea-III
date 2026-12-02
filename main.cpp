#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

#include "Bloque.h"
#include "Disco.h"
#include "Archivos.h"



int main() {

    srand(time(nullptr));

    Disco miDisco(10000, 1024);
    vector<Archivos> ListaArchivos;

    int Min = 100;
    int Max = 5000;

    for(int i = 0; i < 10; i++){

        ListaArchivos.push_back(Archivos(Min, Max));

        if(miDisco.AsignacionContigua(ListaArchivos[i])){
            ListaArchivos[i].printweas();
        }else{
            cout << "No hay espacio po, cagamos" << endl;
            ListaArchivos.pop_back();
            break;
        }

        miDisco.PrintDiscoDeLejo();
        cout << endl << endl;
    }

    miDisco.PrintDiscoPo();

    return 0;
}