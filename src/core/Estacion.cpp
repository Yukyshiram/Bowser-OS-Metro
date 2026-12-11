#include "Estacion.h"

Estacion::Estacion() {
}

Estacion::Estacion(const std::string& nombreEstacion,
                   const std::string& municipio,
                   const std::string& tipo,
                   const std::string& descripcion)
    : nombreEstacion(nombreEstacion),
      municipio(municipio),
      tipo(tipo),
      descripcion(descripcion) {
}

std::string Estacion::getNombreEstacion() const {
    return nombreEstacion;
}

std::string Estacion::getMunicipio() const {
    return municipio;
}

std::string Estacion::getTipo() const {
    return tipo;
}

std::string Estacion::getDescripcion() const {
    return descripcion;
}