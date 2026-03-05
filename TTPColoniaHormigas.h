#ifndef TTPCOLONIAHORMIGAS_H
#define TTPCOLONIAHORMIGAS_H

#include "Estructuras.h"
#include <vector>
#include <random>

struct Hormiga {
    std::vector<int> ruta;
    std::vector<bool> visitadas;
    float tiempoTotal;
    float puntajeZ;
    int cantRobada;
    std::vector<int> itemsRobados; 

    Hormiga(int numCiudades);
};

class TTPColoniaHormigas {
private:
    std::vector<Ciudad> ciudades;
    ConfigTTP config;
    int n;
    
    float m_alpha;
    float m_beta;

    std::vector<float> feromonas;
    std::mt19937 rng;

    void inicializarFeromonas();
    void evaporarFeromonas(float rho);
    void depositarFeromonas(const std::vector<Hormiga>& colonia);
    
    void construirRutaHormiga(Hormiga& h);
    int elegirSiguienteCiudad(int actual, float pesoActual, const Hormiga& h);
    void procesarRobo(int ciudadId, float& pesoActual, float& beneficioTotal, Hormiga& h);

public:
    TTPColoniaHormigas(const std::vector<Ciudad>& listaCiudades, const ConfigTTP& configuracion);
    ResultadoTTP resolver(int episodios, int numHormigas, float rho, float alpha, float beta, int seed = 42);
};

#endif