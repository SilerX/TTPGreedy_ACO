#pragma once
#include "Estructuras.h"
#include <string>
#include <fstream>

class LectorArchivos {
private:
    std::ifstream archivo;
    ProblemaTTP problema;
    int dimension;

    void leerCabecera();
    void leerCoordenadas();
    void leerItems();

public:
    ProblemaTTP leer(std::string rutaArchivo);
};