#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>
#include <algorithm>
#include <limits>

using namespace std;

#include "Bloque.h"
#include "Archivos.h"
#include "Disco.h"

int main(){

    srand(time(nullptr));


    int DiscoMB;
    int BloqueKB;
    int Min, Max;
    int metodo;

    cout << "===== PAPUSIMULADOR DE ARCHIVOS =====" << endl;

    cout << "Tamano del disco (MB): ";
    cin >> DiscoMB;

    cout << "Tamano de cada bloque (KB): ";
    cin >> BloqueKB;

    cout << "Tamano minimo de archivo (Bytes): ";
    cin >> Min;

    cout << "Tamano maximo de archivo (Bytes): ";
    cin >> Max;

    cout << "\nSeleccione su metodo de asignacion po:" << endl;
    cout << "1.- Contigua" << endl;
    cout << "2.- Enlazada" << endl;
    cout << "3.- Indexada" << endl;
    cin >> metodo;

    if(!cin || DiscoMB <= 0 || BloqueKB <= 0 ||
       Min <= 0 || Max < Min || metodo < 1 || metodo > 3){

        cout << "Parametros invalidos po" << endl;
        return 1;
    }

    int Limite = numeric_limits<int>::max();

    if(DiscoMB > Limite / (1024 * 1024) ||
       BloqueKB > Limite / 1024){

        cout << "Tamanyo demasiado grande" << endl;
        return 1;
    }

    int TamañoDisco = DiscoMB * 1024 * 1024;
    int TamañoBloque = BloqueKB * 1024;

    if(TamañoBloque > TamañoDisco ||
       Max > Limite - TamañoBloque){

        cout << "Tamanos invalidos" << endl;
        return 1;
    }

    if(metodo == 3){

        int MaxBloques = (Max + TamañoBloque - 1) / TamañoBloque;

        if(MaxBloques > TamañoBloque / 4){
            cout << "Los archivos pueden superar la capacidad del indice" << endl;
            return 1;
        }
    }


    Disco miDisco(TamañoDisco, TamañoBloque);
    vector<Archivos> ListaArchivos;

    int ArchivosCreados = 0;
    int ArchivosPiteados = 0;

    long long AccesosTotales = 0;
    int CantidadConsultas = 0;

    vector<double> HistorialFragmentacion;

    bool SimulacionActiva = true;


    auto InicioSimulacion = chrono::steady_clock::now();

    auto ProximaCreacion = InicioSimulacion + chrono::seconds(2);
    auto ProximoPiteo = InicioSimulacion + chrono::seconds(30);
    auto ProximoAcceso = InicioSimulacion + chrono::seconds(30);

    cout << "\n===== INICIANDO SIMULACION =====" << endl;


    while(SimulacionActiva){

        auto SiguienteEvento = min({
            ProximaCreacion,
            ProximoPiteo,
            ProximoAcceso
        });

        this_thread::sleep_until(SiguienteEvento);

        auto TiempoTranscurrido =
            chrono::duration_cast<chrono::seconds>(
                SiguienteEvento - InicioSimulacion
            ).count();


        if(SiguienteEvento == ProximoPiteo){

            ProximoPiteo += chrono::seconds(5);

            if(!ListaArchivos.empty()){

                int victima = rand() % ListaArchivos.size();

                cout << "\n[" << TiempoTranscurrido
                     << "s] NOS VAMOS A PITEAR A:" << endl;

                ListaArchivos[victima].printweas();

                if(miDisco.PiteaArchivos(
                    ListaArchivos[victima].getId())){

                    ListaArchivos.erase(
                        ListaArchivos.begin() + victima
                    );

                    ArchivosPiteados++;

                    cout << "Archivo piteado exitosamente" << endl;

                    double Fragmentacion = miDisco.FragmentacionExterna();
                    HistorialFragmentacion.push_back(Fragmentacion);

                    cout << "Fragmentacion externa: "
                         << Fragmentacion << "%" << endl;
                }
            }
        }



        if(SiguienteEvento == ProximoAcceso){

            ProximoAcceso += chrono::seconds(5);

            if(!ListaArchivos.empty()){

                int elegido = rand() % ListaArchivos.size();

                int posicionLogica =
                    rand() % ListaArchivos[elegido].getTamaño();

                int accesos = -1;

                cout << "\n[" << TiempoTranscurrido
                     << "s] ACCESO ALEATORIO" << endl;

                ListaArchivos[elegido].printweas();

                switch(metodo){

                    case 1:
                        accesos = miDisco.AccesoContiguo(
                            ListaArchivos[elegido], posicionLogica);
                        break;

                    case 2:
                        accesos = miDisco.AccesoEnlazado(
                            ListaArchivos[elegido], posicionLogica);
                        break;

                    case 3:
                        accesos = miDisco.AccesoIndexado(
                            ListaArchivos[elegido], posicionLogica);
                        break;
                }

                if(accesos != -1){
                    AccesosTotales += accesos;
                    CantidadConsultas++;
                }else{
                    cout << "Acceso fallido po" << endl;
                }
            }
        }



        if(SiguienteEvento == ProximaCreacion){

            ProximaCreacion += chrono::seconds(2);

            ListaArchivos.emplace_back(Min, Max);

            bool asignado = false;

            cout << "\n[" << TiempoTranscurrido
                 << "s] NUEVO ARCHIVO" << endl;

            switch(metodo){

                case 1:
                    asignado = miDisco.AsignacionContigua(
                        ListaArchivos.back());
                    break;

                case 2:
                    asignado = miDisco.AsignacionEnlazada(
                        ListaArchivos.back());
                    break;

                case 3:
                    asignado = miDisco.asignacionIndexada(
                        ListaArchivos.back());
                    break;
            }

            if(asignado){

                ArchivosCreados++;
                ListaArchivos.back().printweas();

                double Fragmentacion = miDisco.FragmentacionExterna();
                HistorialFragmentacion.push_back(Fragmentacion);

                cout << "Fragmentacion externa: "
                     << Fragmentacion << "%" << endl;

                cout << "Utilizacion del disco: "
                     << miDisco.UtilizacionDisco() << "%" << endl;

            }else{

                ListaArchivos.back().printweas();

                cout << "No hay espacio po, gg ez" << endl;

                ListaArchivos.pop_back();

                SimulacionActiva = false;
            }
        }
    }



    double PromedioAccesos = 0.0;

    if(CantidadConsultas > 0){
        PromedioAccesos =
            static_cast<double>(AccesosTotales) / CantidadConsultas;
    }

    double FragmentacionMaxima = 0.0;

    if(!HistorialFragmentacion.empty()){
        FragmentacionMaxima = *max_element(
            HistorialFragmentacion.begin(),
            HistorialFragmentacion.end()
        );
    }

    cout << "\n===== FIN DE LA SIMULACION =====" << endl;

    cout << "Archivos creados: " << ArchivosCreados << endl;
    cout << "Archivos piteados: " << ArchivosPiteados << endl;
    cout << "Archivos restantes: " << ListaArchivos.size() << endl;

    cout << "Consultas realizadas: " << CantidadConsultas << endl;
    cout << "Accesos totales al disco: " << AccesosTotales << endl;

    if(CantidadConsultas > 0){
        cout << "Promedio de accesos: " << PromedioAccesos << endl;
    }else{
        cout << "Promedio de accesos: Sin consultas realizadas" << endl;
    }

    cout << "Fragmentacion externa maxima: "
         << FragmentacionMaxima << "%" << endl;

    miDisco.PrintEstadisticasDisco();

    return 0;
}