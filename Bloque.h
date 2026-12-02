#pragma once
class Bloque{
    private:
        int Id; //esta es la id del bloque, no del archivo, la pasa el disco al inicializarse
        bool ocupao; //0 pa no, 1 pa si
        int IdArchivo;
        int siguienteBloque; //esto es para la asignacion enlazada, si es -1 es que no hay siguiente bloqueue
        bool esIndice = false;
        vector<int> referencias; //esto es para la asignacion indexada.
    public:
    Bloque(int Id, int IdArchivo){
        this->Id = Id; //1, 2, 3->
        this->ocupao = 0;
        this->IdArchivo = IdArchivo; //inicializado siempre en 0
        this ->siguienteBloque = -1; //inicializado siempre en -1
    }
    
    bool GetEsIndice() const {
        return esIndice;
    }
    void setEsIndice(bool esIndice) {
        this->esIndice = esIndice;
    }

    int getId() {
        return Id;
    }
    
    void AgregarReferencia(int referencia){
    referencias.push_back(referencia);
    }
    const vector<int>& getReferencias() const{
    return referencias;
}

    void LimpiarReferencias(){
    referencias.clear();
    }
    int getSiguienteBloque() {
        return siguienteBloque;
    }

    void setSiguienteBloque(int siguienteBloque) {
        this->siguienteBloque = siguienteBloque;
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
        cout << "Bloque " << Id << ", Ocupado: " << ocupao << ", IdArchivo: " << IdArchivo << "Siguiente: " << siguienteBloque << endl;
        if(esIndice){
    cout << " | INDICE: ";

    for(int referencia : referencias){
        cout << "[" << referencia << "] ";
    }
}
    }
};