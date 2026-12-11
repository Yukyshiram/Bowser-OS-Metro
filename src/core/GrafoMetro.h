#ifndef GRAFOMETRO_H
#define GRAFOMETRO_H

#include "Estacion.h"
#include "RutaResultado.h"

#include <string>
#include <utility>
#include <vector>

class GrafoMetro {
private:
    std::vector<Estacion> estaciones;
    std::vector<std::vector<std::pair<int, int> > > listaAdyacencia;

    int buscarIndiceEstacion(const std::string& nombreEstacion) const;
    bool existeConexion(int origen, int destino) const;

public:
    bool insertarEstacion(const Estacion& estacion);
    bool insertarConexion(const std::string& origen, const std::string& destino, int minutos);
    bool eliminarEstacion(const std::string& nombreEstacion);
    bool eliminarConexion(const std::string& origen, const std::string& destino);
    bool existeEstacion(const std::string& nombreEstacion) const;

    std::vector<std::string> obtenerNombresEstaciones() const;
    std::vector<std::string> obtenerResumenEstaciones() const;
    std::vector<std::string> obtenerResumenConexiones() const;
    std::vector<std::string> obtenerMapaDetallado() const;
    std::vector<std::string> obtenerConexionesDeEstacion(const std::string& nombreEstacion) const;
    std::vector<std::string> obtenerEstacionesAisladas() const;

    RutaResultado calcularRutaMinima(const std::string& origen, const std::string& destino) const;
    void cargarDatosIniciales();
};

#endif