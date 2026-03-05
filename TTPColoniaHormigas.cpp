#include "TTPColoniaHormigas.h"
#include <iostream>
#include <cmath>

using namespace std;

Hormiga::Hormiga(int numCiudades) {
    visitadas.assign(numCiudades, false);
    tiempoTotal = 0.0f;
    puntajeZ = 0.0f;
    cantRobada = 0;
    itemsRobados.clear();
}

TTPColoniaHormigas::TTPColoniaHormigas(const vector<Ciudad>& listaCiudades, const ConfigTTP& configuracion) {
    ciudades = listaCiudades;
    config = configuracion;
    n = ciudades.size();
}

void TTPColoniaHormigas::inicializarFeromonas() {
    try {
        feromonas.assign((size_t)n * n, 1.0f); 
    } catch (const std::bad_alloc& e) {
        feromonas.clear(); 
    }
}

ResultadoTTP TTPColoniaHormigas::resolver(int episodios, int numHormigas, float rho, float alpha, float beta, int seed) {
    ResultadoTTP mejorGlobal;
    mejorGlobal.gananciaZ = -999999999.0f; 
    bool hayMejorGlobal = false;
    
    m_alpha = alpha;
    m_beta = beta;
    rng.seed(seed);
    inicializarFeromonas();

    for (int ep = 0; ep < episodios; ep = ep + 1) {
        vector<Hormiga> colonia;
        for (int k = 0; k < numHormigas; k = k + 1) {
            colonia.emplace_back(n);
            construirRutaHormiga(colonia[k]);
            
            if (hayMejorGlobal == false || colonia[k].puntajeZ > mejorGlobal.gananciaZ) {
                mejorGlobal.gananciaZ = colonia[k].puntajeZ;
                mejorGlobal.ruta = colonia[k].ruta;
                mejorGlobal.objetosRobados = colonia[k].cantRobada;
                hayMejorGlobal = true;

                MejoraHistorica nuevaMejora;
                nuevaMejora.episodio = ep + 1;
                nuevaMejora.gananciaZ = colonia[k].puntajeZ;
                nuevaMejora.ruta = colonia[k].ruta;
                nuevaMejora.items = colonia[k].itemsRobados;
                
                mejorGlobal.historialMejoras.push_back(nuevaMejora);
            }
        }
        evaporarFeromonas(rho);
        depositarFeromonas(colonia);
    }
    return mejorGlobal;
}

void TTPColoniaHormigas::evaporarFeromonas(float rho) {
    for (size_t i = 0; i < feromonas.size(); i = i + 1) {
        feromonas[i] = feromonas[i] * (1.0f - rho);
    }
}

void TTPColoniaHormigas::depositarFeromonas(const vector<Hormiga>& colonia) {
    for (int k = 0; k < colonia.size(); k = k + 1) {
        float deltaTau;
        if (colonia[k].puntajeZ <= 0) {
            deltaTau = 1.0f / colonia[k].tiempoTotal; 
        } else {
            deltaTau = colonia[k].puntajeZ / 1000.0f;
        }
        
        for (size_t i = 0; i < colonia[k].ruta.size() - 1; i = i + 1) {
            int desde = colonia[k].ruta[i];
            int hacia = colonia[k].ruta[i + 1];
            feromonas[desde * n + hacia] = feromonas[desde * n + hacia] + deltaTau;
            feromonas[hacia * n + desde] = feromonas[hacia * n + desde] + deltaTau;
        }
    }
}

void TTPColoniaHormigas::construirRutaHormiga(Hormiga& h) {
    int actual = 0;
    h.visitadas[actual] = true;
    h.ruta.push_back(actual);
    
    float pesoActual = 0.0f;
    float beneficioTotal = 0.0f;

    for (int paso = 1; paso < n; paso = paso + 1) {
        int siguiente = elegirSiguienteCiudad(actual, pesoActual, h);
        float distanciaPaso = ciudades[actual].distanciaA(ciudades[siguiente]);
        
        h.tiempoTotal = h.tiempoTotal + config.calcularTiempo(distanciaPaso, pesoActual);
        actual = siguiente;
        h.visitadas[actual] = true;
        h.ruta.push_back(actual);

        procesarRobo(actual, pesoActual, beneficioTotal, h);
    }

    float distFinal = ciudades[actual].distanciaA(ciudades[0]);
    h.tiempoTotal = h.tiempoTotal + config.calcularTiempo(distFinal, pesoActual);
    h.ruta.push_back(0);
    h.puntajeZ = beneficioTotal - (h.tiempoTotal * config.rentRate);
}

int TTPColoniaHormigas::elegirSiguienteCiudad(int actual, float pesoActual, const Hormiga& h) {
    float sumaDenominador = 0.0f;
    vector<float> probabilidades(n, 0.0f);

    for (int i = 0; i < n; i = i + 1) {
        if (h.visitadas[i] == false) {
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

            float heuristica = 0.0f;
            if (hayItemsValidos == true) {
                if (mejorBeneficioNeto > 0.0f) {
                    heuristica = mejorBeneficioNeto / (dist * pesoDelMejor);
                } else {
                    float beneficioNegativo = std::abs(mejorBeneficioNeto);
                    if (beneficioNegativo == 0.0f) {
                        heuristica = 1.0f / (dist * pesoDelMejor);
                    } else {
                        heuristica = 1.0f / (beneficioNegativo * dist * pesoDelMejor);
                    }
                }
            } else {
                heuristica = 1.0f / dist; 
            }

            float tau = feromonas[actual * n + i]; 
            probabilidades[i] = std::pow(tau, m_alpha) * std::pow(heuristica, m_beta);
            sumaDenominador = sumaDenominador + probabilidades[i];
        }
    }

    uniform_real_distribution<float> distProb(0.0f, 1.0f);
    float tiroDado = distProb(rng) * sumaDenominador;
    float acumulado = 0.0f;

    for (int i = 0; i < n; i = i + 1) {
        if (h.visitadas[i] == false) {
            acumulado = acumulado + probabilidades[i];
            if (acumulado >= tiroDado) { return i; }
        }
    }
    for (int i = 0; i < n; i = i + 1) { 
        if(h.visitadas[i] == false) { return i; }
    }
    return -1;
}

void TTPColoniaHormigas::procesarRobo(int ciudadId, float& pesoActual, float& beneficioTotal, Hormiga& h) {
    float distEstimadaAlFinal = ciudades[ciudadId].distanciaA(ciudades[0]);
    for (int m = 0; m < ciudades[ciudadId].items.size(); m = m + 1) {
        Item itemTemporal = ciudades[ciudadId].items[m];
        if (pesoActual + itemTemporal.peso <= config.capacidadMochila) {
            float tiempoSin = config.calcularTiempo(distEstimadaAlFinal, pesoActual);
            float tiempoCon = config.calcularTiempo(distEstimadaAlFinal, pesoActual + itemTemporal.peso);
            float costoExtra = (tiempoCon - tiempoSin) * config.rentRate;
            
            if (itemTemporal.beneficio > costoExtra) {
                pesoActual = pesoActual + itemTemporal.peso;
                beneficioTotal = beneficioTotal + itemTemporal.beneficio;
                h.cantRobada = h.cantRobada + 1;
                h.itemsRobados.push_back(itemTemporal.id);
            }
        }
    }
}