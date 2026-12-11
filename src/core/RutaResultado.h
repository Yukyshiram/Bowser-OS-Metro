#ifndef RUTARESULTADO_H
#define RUTARESULTADO_H

#include <string>
#include <vector>

struct RutaResultado {
    bool encontrada;
    std::vector<std::string> ruta;
    std::vector<std::string> detalleTramos;
    std::vector<std::string> visitados;
    int pesoTotal;
    std::string mensaje;

    RutaResultado()
        : encontrada(false), pesoTotal(0) {
    }
};

#endif