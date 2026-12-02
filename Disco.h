#pragma once
#include "Bloque.h"
#include "Archivos.h"

class Disco{
    private:
        int tamañoDisco; //En bytes
        int bloquesTotales;
        int TamañoBloque; //En bytes
        vector<Bloque> bloques;

    public:

    Disco(int tamañoDisco, int tamañoBloque){
        this->tamañoDisco = tamañoDisco;
        this->TamañoBloque = tamañoBloque;
        this->bloquesTotales = tamañoDisco / TamañoBloque;
        for(int i = 0; i < bloquesTotales; i++){
        bloques.push_back(Bloque(i, 0));
        }
    }

    void PrintDiscoDeLejo(){
        for(int i = 0; i < bloquesTotales; i++){
            cout << bloques[i].getOcupao() << " ";
        }
    }

    int HayNespaciosJuntosDisponibles(int cantidadBloquesNecesarios){
        int counter = 0;
        for(int i = 0; i < bloquesTotales; i++){
            if(bloques[i].getOcupao() == 0){
                counter++;
                if(counter == cantidadBloquesNecesarios){
                    return i - cantidadBloquesNecesarios + 1; // Retorna el índice del primer bloque disponible
                }
            }else{
                counter = 0;
            }
        }
        return -1;
    }


    void PrintDiscoPo(){
        for(int i = 0; i < bloquesTotales; i++){
        bloques[i].printBloque();
        }
    }

    bool AsignacionContigua(Archivos &archivo){
        int BloquesNecesarios = (archivo.getTamaño() + TamañoBloque - 1) / TamañoBloque;
        int inicio = HayNespaciosJuntosDisponibles(BloquesNecesarios);
        if(inicio != -1){
            for(int i = inicio; i < inicio + BloquesNecesarios; i++){
        bloques[i].setOcupao(1);
        bloques[i].setIdArchivo(archivo.getId());
        archivo.AsignaBloques(i);
        }
        return true;
    }else{
        return false;
    }
}
};