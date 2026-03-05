#include "TTPGreedy.h"
#include <iostream>
#include <cmath>

using namespace std;

TTPGreedy::TTPGreedy(const vector<Ciudad>& listaCiudades, const ConfigTTP& configuracion) {
    ciudades = listaCiudades;
    config = configuracion;
}

ResultadoTTP TTPGreedy::resolver() {
    int n = ciudades.size();
    vector<bool> visitadas(n, false);
    ResultadoTTP resultado;
    
    int actual = 0;
    visitadas[actual] = true;
    resultado.ruta.push_back(actual);
    
    float pesoActual = 0.0f;
    float tiempoTotal = 0.0f;
    float beneficioTotal = 0.0f;

    for (int paso = 1; paso < n; paso = paso + 1) {
        int mejorSiguiente = -1;
        float mejorScore = 0.0f;
        bool primerCandidato = true;

        for (int i = 0; i < n; i = i + 1) {
            if (visitadas[i] == false) {
                float dist = ciudades[actual].distanciaA(ciudades[i]);
                float distEstimadaAlFinal = ciudades[i].distanciaA(ciudades[0]);
                
                float mejorBeneficioNeto = -9999999.0f; 
                float pesoDelMejor = 0.0f;
                bool hayItemsValidos = false;
                
                for (int m = 0; m < ciudades[i].items.size(); m = m + 1) {
                    Item itemTemporal = ciudades[i].items[m];
                    
                    if (pesoActual + itemTemporal.peso <= config.capacidadMochila) {
                        hayItemsValidos = true;
                        float tiempoSin = config.calcularTiempo(distEstimadaAlFinal, pesoActual);
                        float tiempoCon = config.calcularTiempo(distEstimadaAlFinal, pesoActual + itemTemporal.peso);
                        float costoExtra = (tiempoCon - tiempoSin) * config.rentRate;
                        
                        float beneficioNeto = itemTemporal.beneficio - costoExtra;
                        
                        if (beneficioNeto > mejorBeneficioNeto) {
                            mejorBeneficioNeto = beneficioNeto;
                            pesoDelMejor = itemTemporal.peso;
                        }
                    }
                }

                float score = 0.0f;
                if (hayItemsValidos) {
                        if (mejorBeneficioNeto > 0.0f) {
                            score = mejorBeneficioNeto / (dist * pesoDelMejor);
                        } 
                        else if (mejorBeneficioNeto == 0.0f) {
                            score = 1.0f / (dist * pesoDelMejor);
                        } 
                        else {
                            float loss = std::abs(mejorBeneficioNeto);
                            score = 1.0f / (loss * dist * pesoDelMejor);
                        }
                    } 
                else {
                    score = 1.0f / dist;
                }
            }
        }

        float distanciaAlSiguiente = ciudades[actual].distanciaA(ciudades[mejorSiguiente]);
        tiempoTotal = tiempoTotal + config.calcularTiempo(distanciaAlSiguiente, pesoActual);
        
        actual = mejorSiguiente;
        visitadas[actual] = true;
        resultado.ruta.push_back(actual);

        float distFinalSiguiente = ciudades[actual].distanciaA(ciudades[0]);
        for (int m = 0; m < ciudades[actual].items.size(); m = m + 1) {
            Item itemTemporal = ciudades[actual].items[m];
            
            if (pesoActual + itemTemporal.peso <= config.capacidadMochila) {
                float tiempoSin = config.calcularTiempo(distFinalSiguiente, pesoActual);
                float tiempoCon = config.calcularTiempo(distFinalSiguiente, pesoActual + itemTemporal.peso);
                float costoExtra = (tiempoCon - tiempoSin) * config.rentRate;

                if (itemTemporal.beneficio > costoExtra) {
                    pesoActual = pesoActual + itemTemporal.peso;
                    beneficioTotal = beneficioTotal + itemTemporal.beneficio;
                    resultado.objetosRobados = resultado.objetosRobados + 1;
                }
            }
        }
    }

    float distFinal = ciudades[actual].distanciaA(ciudades[0]);
    tiempoTotal = tiempoTotal + config.calcularTiempo(distFinal, pesoActual);
    resultado.ruta.push_back(0);

    resultado.gananciaZ = beneficioTotal - (tiempoTotal * config.rentRate);
    
    return resultado;
}