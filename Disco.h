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

    bool HayNespaciosSeparaosDisponibles(int cantidadBloquesNecesarios){
        int counter = 0;
        for(int i = 0; i < bloquesTotales; i++){
            if(bloques[i].getOcupao() == 0){
                counter++;
                if(counter == cantidadBloquesNecesarios){
                    return true; // Retorna true si hay espacios separados disponibles
                }
            }
        }
        return false;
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

    bool AsignacionEnlazada(Archivos &archivo){
                    int EspacioUtil = TamañoBloque - 4; // 4 bytes para el puntero al siguiente bloque

        int BloquesNecesarios = (archivo.getTamaño() + EspacioUtil - 1) / EspacioUtil;
        int ultimoBloque = -1;
        int counter = 0;
        if(HayNespaciosSeparaosDisponibles(BloquesNecesarios)){
            for(int i = 0; i < bloquesTotales && counter < BloquesNecesarios; i++){
                if(bloques[i].getOcupao() == 0){
                bloques[i].setOcupao(1);
                bloques[i].setIdArchivo(archivo.getId());
                bloques[i].setSiguienteBloque(-1); // Inicializa el siguiente bloque como -1
                archivo.AsignaBloques(i);
                if(ultimoBloque != -1){
                    bloques[ultimoBloque].setSiguienteBloque(i);
                }

                ultimoBloque = i;
                counter++;

            }        
        }
        return true;
    }else{
            return false;
        }
    }

    bool asignacionIndexada(Archivos &archivo){
        int BloquesNecesarios = (archivo.getTamaño() + TamañoBloque - 1) / TamañoBloque;
        int BloquesTotalesNecesarios = BloquesNecesarios + 1; // +1 para el bloque de índice

        int CapacidadIndice = TamañoBloque / 4;

    if(BloquesNecesarios > CapacidadIndice){
    return false;
    }

        if(HayNespaciosSeparaosDisponibles(BloquesTotalesNecesarios)){
            int bloqueIndice = -1;
            int counter = 0;
            for(int i = 0; i < bloquesTotales && counter < BloquesTotalesNecesarios; i++){
                if(bloques[i].getOcupao() == 0){
                    bloques[i].setOcupao(1);
                    bloques[i].setIdArchivo(archivo.getId());
                    
                    if(counter == 0){
                        bloqueIndice = i;
                        bloques[i].setEsIndice(true);
                    }else{
                        bloques[bloqueIndice].AgregarReferencia(i);        archivo.AsignaBloques(i);            }
                    counter++;
                }
            }
            archivo.setBloqueIndice(bloqueIndice);
            return true;
        }else{
            return false;
        }
    }

    bool PiteaArchivos(int IdArchivo){
        bool encontrado = false;
        for(int i = 0; i < bloquesTotales; i++){
            if(bloques[i].getIdArchivo() == IdArchivo){
                bloques[i].setOcupao(0);
                bloques[i].setIdArchivo(0);
                bloques[i].setSiguienteBloque(-1);
                bloques[i].setEsIndice(false);
                bloques[i].LimpiarReferencias();
                encontrado = true;
            }
        }
        return encontrado;
    }

    int AccesoContiguo(Archivos &archivo, int posicionLogica){
        int BloquesNecesarios = (archivo.getTamaño() + TamañoBloque - 1) / TamañoBloque;
        if(posicionLogica < 0 || posicionLogica >= archivo.getTamaño()){
            return -1; // Posición lógica fuera de rango
        }
        int bloqueFisico = archivo.getBloqueIndice() + (posicionLogica / TamañoBloque);
        if(bloqueFisico >= archivo.getBloqueIndice() + BloquesNecesarios){
            return -1; // Bloque físico fuera de rango
        }
        return bloqueFisico;
    }
    
};