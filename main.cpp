#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

#include "CreacionArchivos.h";



int main() {

        srand(time(nullptr));

    vector<Archivos> ListaArchivos;

    int Min = 100;
    int Max = 5000;

    for (int i = 0; i < 10; i++) {
        ListaArchivos.push_back(Archivos(Min, Max));
        ListaArchivos[i].printweas();
    }

    return 0;
}