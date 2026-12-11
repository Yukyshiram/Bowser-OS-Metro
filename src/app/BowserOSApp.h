#ifndef BOWSEROSAPP_H
#define BOWSEROSAPP_H

#include "../core/GrafoMetro.h"

#include <string>
#include <vector>

class BowserOSApp {
private:
    GrafoMetro grafo;
    bool enEjecucion;

    void mostrarMenuPrincipal();
    void mostrarEstaciones();
    void mostrarConexiones();
    void mostrarMapaCompleto();
    void mostrarConexionesDeEstacion();
    void conectarEstacionAislada();
    void ejecutarDemoGuiada();
    void crearEstacion();
    void crearConexion();
    void eliminarEstacion();
    void eliminarConexion();
    void calcularRutaMinima(bool modoDemostracion);

    std::string leerTextoNoVacio(const std::string& mensaje);
    int leerEnteroPositivo(const std::string& mensaje);
    int seleccionarEstacion(const std::string& titulo, const std::vector<std::string>& estaciones);
    std::vector<std::string> obtenerDestinosDisponibles(const std::string& estacionExcluida) const;
    void mostrarMensaje(const std::string& titulo,
                        const std::string& mensaje,
                        const std::string& color);
    void mostrarResultadoRuta(const std::string& titulo,
                              const std::string& origen,
                              const std::string& destino,
                              const RutaResultado& resultado,
                              bool incluirVisitados);

public:
    BowserOSApp();
    void ejecutar();
};

#endif