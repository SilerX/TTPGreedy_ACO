#include <iostream>
#include <fstream>
#include <chrono>
#include <filesystem>
#include <iomanip>
#include <cmath>
#include <vector>

#include "Estructuras.h"
#include "LectorArchivos.h"
#include "TTPColoniaHormigas.h"

using namespace std;
namespace fs = std::filesystem;

void exportarHistorialProfesor(const vector<MejoraHistorica>& historial, const string& rutaBase) {
    if(historial.empty()) return;

    ofstream archRutas(rutaBase + "_rutas.csv");
    if (archRutas.is_open()) {
        archRutas << "Paso";
        for (int i = 0; i < historial.size(); i++) {
            archRutas << ",Episodio_" << historial[i].episodio << "_Z_" << fixed << setprecision(2) << historial[i].gananciaZ;
        }
        archRutas << "\n";

        int maxRuta = 0;
        for (int i = 0; i < historial.size(); i++) if (historial[i].ruta.size() > maxRuta) maxRuta = historial[i].ruta.size();

        for (int fila = 0; fila < maxRuta; fila++) {
            archRutas << fila;
            for (int i = 0; i < historial.size(); i++) {
                archRutas << ",";
                if (fila < historial[i].ruta.size()) archRutas << historial[i].ruta[fila];
            }
            archRutas << "\n";
        }
        archRutas.close();
    }

    ofstream archItems(rutaBase + "_items.csv");
    if (archItems.is_open()) {
        archItems << "OrdenRobo";
        for (int i = 0; i < historial.size(); i++) {
            archItems << ",Episodio_" << historial[i].episodio;
        }
        archItems << "\n";

        int maxItems = 0;
        for (int i = 0; i < historial.size(); i++) if (historial[i].items.size() > maxItems) maxItems = historial[i].items.size();

        for (int fila = 0; fila < maxItems; fila++) {
            archItems << fila;
            for (int i = 0; i < historial.size(); i++) {
                archItems << ",";
                if (fila < historial[i].items.size()) archItems << historial[i].items[fila];
            }
            archItems << "\n";
        }
        archItems.close();
    }
}

void procesarInstancia(const string& rutaArchivo, const string& nombreArchivo, ofstream& maestro, const string& dirResultados) {
    cout << "\n======================================================\n";
    cout << " procesando: " << nombreArchivo << endl;
    
    LectorArchivos lector;
    ProblemaTTP problema = lector.leer(rutaArchivo);
    if (problema.valido == false) return;

    // Hiperparámetros utlizados para berlin52 y a280
    float rho = 0.15f;   
    float alpha = 1.0f;  
    float beta = 3.0f;   
    int repeticiones = 10; 
    int episodios = 500;
    int numHormigas = 70;

    cout << "Iniciando ACO (" << repeticiones << " repeticiones de " << episodios << " episodios)... \n";
    
    string nombreLimpio = nombreArchivo.substr(0, nombreArchivo.find(".ttp"));
    string dirInstancia = dirResultados + "/" + nombreLimpio;
    if (fs::exists(dirInstancia) == false) fs::create_directory(dirInstancia);

    ResultadoTTP mejorACOGlobal;
    bool hayMejorGlobal = false; 

    for (int rep = 1; rep <= repeticiones; rep++) {
        cout << "  -> Repeticion " << rep << " ... ";
        TTPColoniaHormigas aco(problema.ciudades, problema.config);
        ResultadoTTP resA = aco.resolver(episodios, numHormigas, rho, alpha, beta, 1000 + rep); 
        
        if (resA.ruta.empty() == false) {
            cout << "Mejor Z: " << fixed << setprecision(2) << resA.gananciaZ << "\n";
            string rutaBase = dirInstancia + "/historial_repeticion_" + to_string(rep);
            exportarHistorialProfesor(resA.historialMejoras, rutaBase);

            if (hayMejorGlobal == false || resA.gananciaZ > mejorACOGlobal.gananciaZ) {
                mejorACOGlobal = resA;
                hayMejorGlobal = true;
            }
        }
    }
    cout << "Mejor instacia global: " << mejorACOGlobal.gananciaZ << endl;
    maestro << nombreArchivo << "," << mejorACOGlobal.gananciaZ << "," << mejorACOGlobal.objetosRobados << "\n";
}

int main() {
    string dirInstancias = "./instancias_utilizadas"; 
    string dirResultados = "./resultados_berlin52_a280"; 

    if (fs::exists(dirInstancias) == false) fs::create_directory(dirInstancias);
    if (fs::exists(dirResultados) == false) fs::create_directory(dirResultados);

    ofstream maestro(dirResultados + "/resumen_bests.csv");
    maestro << "Instancia,Mejor_Z_Encontrado,Objetos_Robados\n";

    for (const auto& entry : fs::directory_iterator(dirInstancias)) {
        if (entry.path().extension() == ".ttp") {
            procesarInstancia(entry.path().string(), entry.path().filename().string(), maestro, dirResultados);
        }
    }
    maestro.close();
    cout << "\n=== Pruebas finalizadas ===" << endl;
    return 0;
}