#pragma once
class Archivos {
private:
    string nombre;
    string tipo;
    int tamaño; // En bytes muahaha
    vector<int> bloquesAsignados;
    int Id;
    inline static int IdSiguientosa = 1; // Variable estática para generar IDs únicos

public:
    Archivos(int Min, int Max) {

        string papuNombres[] = {"TareaSistemas", "MiTesisFINAL", "MiTesisFINALFINAL", "Pokemon", "MiTesisFINALFINALFINAL", "MiTesisFINALFINALFINALFINAL", "MiJuegoSoñado", "CartaDeAmenazaALaUniversidad", "Idea para GPT 2", "HatsunemikuMiamor", "MiTesisAHORASIQUEFINAL", "InformeSinEvidencias", "JustificacionDelChamuyo", "AnexoQueNadieVaALeer", "FotoQueSeNosOlvidoSacar", "TorpedoKKT", "SimplexParaSimios", "FaradayYLaConchetumare", "TransformadaZAMisEnemigos", "FourierMeArruinoLaVida", "VivadoNoResponde", "UbuntuSeMurio", "WindowsDefinitivamenteOriginal", "MinecraftCon800Mods", "RAMDescargable", "HatsuneMikuEn4K", "HatsuneMikuEn8K", "MikuPresidente", "UmaMusumeCompetitivo", "CaballoGacha", "GoldShip", "UmaMusume", "ReZeroTemporada7", "SubaruSufriendo", "RemEsReal", "MonikaMiDiosa", "LinkZeldaR34", "Portal3Confirmado", "HalfLife3AhoraSi", "GTA7Filtraciones", "DanteFromTheDevilMayCrySeries", "DarkSoulsSinMorir", "OmoriFinalFeliz", "IsaacBuildPerfecta", "Fortinaiti", "TeamFortress3", "FNAFLoreResumidoEn800Paginas", "SCPQueMeEncontreEnRecoleta", "31MinutosLostMedia", "TulioTrivinoEnAssembly", "JuanCarlosBodoqueEvadiendoImpuestos", "Poto", "Otop", "Topo", "HardLinkDelPoto", "SoftLinkDelPoto", "InodoSexagesimal", "RAID69", "SegmentacionDeMiCordura", "NOOPNOOPNOOP", "R0MiVariableFavorita", "RegistroDeMisFracasos", "SegmentationFault", "CoreDumped", "FuncionaNoTocar", "NoFuncionaPeroNoTocar", "CodigoRobadoDeMiYoDelPasado", "CodigoQueNiYoEntiendo", "MainDefinitivo", "MainDefinitivo2", "BackupDelBackup", "READMEQueNadieLee", "CommitPorFavorFunciona", "GitPushConFe", "DockerDentroDeDocker", "FFmpegMisEnemigos", "PromedioQueNoQuieroVer"};
        string papuTipos[] = {".txt", ".exe", ".pdf", ".jpg",".mp4",".zip",".docx", ".rar",".pptx", ".xlsx", ".html", ".css", ".js", ".cpp", ".h", ".watoncito"};
        nombre = papuNombres[rand() % 77];
        tipo = papuTipos[rand() % 16];
        tamaño = Min + rand() % (Max - Min + 1);
        Id = IdSiguientosa++;
    }

    void AsignaBloques(int bloquetraspasao){
        bloquesAsignados.push_back(bloquetraspasao);
    }

    void printweas(){
        cout << "Nombre: " << nombre << "" << tipo << ", Tamaño: " << tamaño << " bytes" << ", Id: " << Id << endl;
        cout << "Bloques asignados: ";
        if(bloquesAsignados.empty()){
            cout << "No hay bloques asignados todavia" << endl;
        }else{
            for(int bloque : bloquesAsignados){
        cout << "[" << bloque << "] ";
        }   
        }
        cout << endl;
    }

    int getId() const {
    return Id;
}
    int getTamaño() const {
        return tamaño;
    }

};