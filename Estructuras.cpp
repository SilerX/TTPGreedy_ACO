#include "Estructuras.h"
#include <cmath>

float Ciudad::distanciaA(const Ciudad& otra) const {
    float dx = x - otra.x;
    float dy = y - otra.y;
    return std::sqrt(dx * dx + dy * dy);
}

float ConfigTTP::calcularTiempo(float distancia, float peso) const {
    float velocidad = maxSpeed - (peso * (maxSpeed - minSpeed) / capacidadMochila);
    if (velocidad < minSpeed) {
        velocidad = minSpeed;
    }
    return distancia / velocidad;
}