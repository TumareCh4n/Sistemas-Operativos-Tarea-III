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

    if(posicionLogica < 0 || posicionLogica >= archivo.getTamaño()){
        return -1;
    }

    int BloqueLogico = posicionLogica / TamañoBloque;
    int Offset = posicionLogica % TamañoBloque;
    int PrimerBloque = archivo.getPrimerBloque();

    if(PrimerBloque == -1){
        return -1;
    }

    int BloqueFisico = PrimerBloque + BloqueLogico;

    if(BloqueFisico < 0 || BloqueFisico >= bloquesTotales){
        return -1;
    }

    cout << "Accediendo al archivo ID: " << archivo.getId() << endl;
    cout << "Posicion logica: " << posicionLogica << endl;
    cout << "Bloque logico: " << BloqueLogico << endl;
    cout << "Bloque fisico: " << BloqueFisico << endl;
    cout << "Offset: " << Offset << endl;
    cout << "Accesos realizados: 1" << endl;

    return 1;
}

    int AccesoEnlazado(Archivos &archivo, int posicionLogica){

        

    if(posicionLogica < 0 || posicionLogica >= archivo.getTamaño()){
        return -1;
    }

    int EspacioUtil = TamañoBloque - 4;
    int BloqueLogico = posicionLogica / EspacioUtil;
    int Offset = posicionLogica % EspacioUtil;

    int BloqueFisico = archivo.getPrimerBloque();

    if(BloqueFisico < 0 || BloqueFisico >= bloquesTotales){
        return -1;
    }

    for(int i = 0; i < BloqueLogico; i++){

        BloqueFisico = bloques[BloqueFisico].getSiguienteBloque();

        if(BloqueFisico < 0 || BloqueFisico >= bloquesTotales){
            return -1;
        }
    }

    int accesos = BloqueLogico + 1;

    cout << "Accediendo al archivo ID: " << archivo.getId() << endl;
    cout << "Posicion logica: " << posicionLogica << endl;
    cout << "Bloque logico: " << BloqueLogico << endl;
    cout << "Bloque fisico: " << BloqueFisico << endl;
    cout << "Offset: " << Offset << endl;
    cout << "Accesos realizados: " << accesos << endl;

    return accesos;
}

    int AccesoIndexado(Archivos &archivo, int posicionLogica){

    if(posicionLogica < 0 || posicionLogica >= archivo.getTamaño()){
        return -1;
    }

    int BloqueLogico = posicionLogica / TamañoBloque;
    int Offset = posicionLogica % TamañoBloque;

    int bloqueIndice = archivo.getBloqueIndice();

    if(bloqueIndice < 0 || bloqueIndice >= bloquesTotales){
        return -1;
    }

    const vector<int> &referencias = bloques[bloqueIndice].getReferencias();

    if(BloqueLogico < 0 || BloqueLogico >= static_cast<int>(referencias.size())){
    return -1;
}

    int BloqueFisico = referencias[BloqueLogico];

    if(BloqueFisico < 0 || BloqueFisico >= bloquesTotales){
        return -1;
    }

    cout << "Accediendo al archivo ID: " << archivo.getId() << endl;
    cout << "Posicion logica: " << posicionLogica << endl;
    cout << "Bloque logico: " << BloqueLogico << endl;
    cout << "Bloque fisico: " << BloqueFisico << endl;
    cout << "Offset: " << Offset << endl;
    cout << "Accesos realizados: 2" << endl;

    return 2;}


    int CantidadBloquesLibres(){
    int counter = 0;

    for(int i = 0; i < bloquesTotales; i++){
        if(bloques[i].getOcupao() == 0){
            counter++;
        }
    }

    return counter;
}

int MayorEspacioContiguo(){
    int counter = 0;
    int mayor = 0;

    for(int i = 0; i < bloquesTotales; i++){
        if(bloques[i].getOcupao() == 0){
            counter++;

            if(counter > mayor){
                mayor = counter;
            }
        }else{
            counter = 0;
        }
    }

    return mayor;
}

double FragmentacionExterna(){
    int libres = CantidadBloquesLibres();
    int mayor = MayorEspacioContiguo();

    if(libres == 0){
        return 0.0;
    }

    return (1.0 - static_cast<double>(mayor) / libres) * 100.0;
}

double UtilizacionDisco(){
    if(bloquesTotales == 0){
        return 0.0;
    }

    int ocupados = bloquesTotales - CantidadBloquesLibres();

    return static_cast<double>(ocupados) / bloquesTotales * 100.0;
}

void PrintEstadisticasDisco(){
    cout << "\n===== ESTADISTICAS DEL PAPUDISCO =====" << endl;
    cout << "Bloques totales: " << bloquesTotales << endl;
    cout << "Bloques libres: " << CantidadBloquesLibres() << endl;
    cout << "Bloques ocupados: " << bloquesTotales - CantidadBloquesLibres() << endl;
    cout << "Mayor espacio contiguo: " << MayorEspacioContiguo() << endl;
    cout << "Fragmentacion externa: " << FragmentacionExterna() << "%" << endl;
    cout << "Utilizacion del disco: " << UtilizacionDisco() << "%" << endl;
}
};