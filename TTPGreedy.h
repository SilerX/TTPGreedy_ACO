#pragma once
#include "Estructuras.h"
#include <vector>

class TTPGreedy {
private:
    std::vector<Ciudad> ciudades;
    ConfigTTP config;
    std::vector<bool> visitadas;
    
    float pesoActual;
    float beneficioTotal;
    float tiempoTotal;
    int objetosRobados;

    int encontrarSiguienteCiudad(int actual, float& distanciaPaso);
    void robarItemsEnCiudad(int ciudadId);

public:
    TTPGreedy(const std::vector<Ciudad>& listaCiudades, const ConfigTTP& configuracion);
    ResultadoTTP resolver();
};