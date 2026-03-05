#include "LectorArchivos.h"
#include <sstream>
#include <iostream>

using namespace std;

ProblemaTTP LectorArchivos::leer(string rutaArchivo) {
    archivo.open(rutaArchivo);
    if (archivo.is_open() == false) {
        cout << "Error: No se pudo abrir " << rutaArchivo << endl;
        problema.valido = false;
        return problema;
    }

    leerCabecera();
    leerCoordenadas();
    leerItems();

    archivo.close();
    problema.valido = true;
    return problema;
}

void LectorArchivos::leerCabecera() {
    string linea;
    while (getline(archivo, linea)) {
        if (linea.find("DIMENSION") != string::npos) {
            size_t pos = linea.find(":");
            dimension = stoi(linea.substr(pos + 1));
            problema.ciudades.resize(dimension);
        }
        else if (linea.find("CAPACITY OF KNAPSACK") != string::npos) {
            size_t pos = linea.find(":");
            problema.config.capacidadMochila = stof(linea.substr(pos + 1));
        }
        else if (linea.find("MIN SPEED") != string::npos) {
            size_t pos = linea.find(":");
            problema.config.minSpeed = stof(linea.substr(pos + 1));
        }
        else if (linea.find("MAX SPEED") != string::npos) {
            size_t pos = linea.find(":");
            problema.config.maxSpeed = stof(linea.substr(pos + 1));
        }
        else if (linea.find("RENTING RATIO") != string::npos) {
            size_t pos = linea.find(":");
            problema.config.rentRate = stof(linea.substr(pos + 1));
        }
        else if (linea.find("NODE_COORD_SECTION") != string::npos) {
            break;
        }
    }
}

void LectorArchivos::leerCoordenadas() {
    string linea;
    for (int i = 0; i < dimension; i = i + 1) {
        getline(archivo, linea);
        stringstream ss(linea);
        int idStr;
        float xStr, yStr;
        ss >> idStr >> xStr >> yStr;
        
        problema.ciudades[i].id = idStr - 1; 
        problema.ciudades[i].x = xStr;
        problema.ciudades[i].y = yStr;
    }
}

void LectorArchivos::leerItems() {
    string linea;
    while (getline(archivo, linea)) {
        if (linea.find("ITEMS SECTION") != string::npos) break;
    }

    while (getline(archivo, linea)) {
        if (linea.empty() || linea.find("EOF") != string::npos) break;
        stringstream ss(linea);
        int itemId;
        float beneficio, peso;
        int nodoId;
        ss >> itemId >> beneficio >> peso >> nodoId;
        
        Item nuevoItem;
        nuevoItem.id = itemId;
        nuevoItem.beneficio = beneficio;
        nuevoItem.peso = peso;
        
        int ciudadReal = nodoId - 1; 
        problema.ciudades[ciudadReal].items.push_back(nuevoItem);
    }
}