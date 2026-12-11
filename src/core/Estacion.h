#ifndef ESTACION_H
#define ESTACION_H

#include <string>

class Estacion {
private:
    std::string nombreEstacion;
    std::string municipio;
    std::string tipo;
    std::string descripcion;

public:
    Estacion();
    Estacion(const std::string& nombreEstacion,
             const std::string& municipio,
             const std::string& tipo,
             const std::string& descripcion);

    std::string getNombreEstacion() const;
    std::string getMunicipio() const;
    std::string getTipo() const;
    std::string getDescripcion() const;
};

#endif