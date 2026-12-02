#pragma once
class Bloque{
    private:
        int Id; //esta es la id del bloque, no del archivo, la pasa el disco al inicializarse
        bool ocupao; //0 pa no, 1 pa si
        int IdArchivo;
    public:
    Bloque(int Id, int IdArchivo){
        this->Id = Id; //1, 2, 3->
        this->ocupao = 0;
        this->IdArchivo = IdArchivo; //inicializado siempre en 0
    }

    int getId() {
        return Id;
    }
    
    void setOcupao(bool ocupao) {
        this->ocupao = ocupao;
    }

    bool getOcupao() {
        return ocupao;
    }

    void setIdArchivo(int IdArchivo) {
        this->IdArchivo = IdArchivo;
    }
    int getIdArchivo() {
        return IdArchivo;
    }

    void printBloque(){
        cout << "Bloque " << Id << ", Ocupado: " << ocupao << ", IdArchivo: " << IdArchivo << endl;
    }
};