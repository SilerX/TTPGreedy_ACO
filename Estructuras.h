#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

#include <vector>
#include <string>

struct MejoraHistorica {
    int episodio;
    float gananciaZ;
    std::vector<int> ruta;
    std::vector<int> items;
};

struct Item {
    int id;
    float beneficio;
    float peso;
    int nodoActual;
};

struct Ciudad {
    int id;
    float x;
    float y;
    std::vector<Item> items;
    float distanciaA(const Ciudad& otra) const;
};

struct ConfigTTP {
    int dimension;
    int numItems;
    float capacidadMochila;
    float minSpeed;
    float maxSpeed;
    float rentRate;
    float calcularTiempo(float distancia, float pesoActual) const;
};

struct ProblemaTTP {
    std::string nombre;
    ConfigTTP config;
    std::vector<Ciudad> ciudades;
    bool valido = false;
};

struct ResultadoTTP {
    float gananciaZ;
    std::vector<int> ruta;
    int objetosRobados;
    std::vector<MejoraHistorica> historialMejoras; 
};

#endif