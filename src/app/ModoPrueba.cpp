#include "ModoPrueba.h"

#include "../core/Estacion.h"
#include "../core/GrafoMetro.h"
#include "../core/RutaResultado.h"

#include <iostream>
#include <string>
#include <vector>

namespace {
void imprimirLineas(const std::vector<std::string>& lineas) {
    for (std::size_t i = 0; i < lineas.size(); ++i) {
        std::cout << lineas[i] << '\n';
    }
}
}

void ejecutarModoPrueba(int argc, char* argv[]) {
    GrafoMetro grafo;
    grafo.cargarDatosIniciales();
    std::string comando = argv[1];

    if (comando == "--test-listado") {
        imprimirLineas(grafo.obtenerResumenEstaciones());
        std::cout << '\n';
        imprimirLineas(grafo.obtenerResumenConexiones());
        return;
    }

    if (comando == "--test-mapa") {
        imprimirLineas(grafo.obtenerMapaDetallado());
        return;
    }

    if (comando == "--test-conexiones-estacion" && argc >= 3) {
        imprimirLineas(grafo.obtenerConexionesDeEstacion(argv[2]));
        return;
    }

    if (comando == "--test-aisladas") {
        std::vector<std::string> aisladas = grafo.obtenerEstacionesAisladas();
        if (aisladas.empty()) {
            std::cout << "No hay estaciones aisladas.\n";
        } else {
            imprimirLineas(aisladas);
        }
        return;
    }

    if (comando == "--test-dijkstra" && argc >= 4) {
        RutaResultado resultado = grafo.calcularRutaMinima(argv[2], argv[3]);
        if (!resultado.encontrada) {
            std::cout << resultado.mensaje << '\n';
            return;
        }

        std::cout << "Ruta minima:\n";
        imprimirLineas(resultado.ruta);
        std::cout << "Peso total: " << resultado.pesoTotal << " minutos\n";
        std::cout << "Detalle por tramo:\n";
        imprimirLineas(resultado.detalleTramos);
        std::cout << "Visitados:\n";
        imprimirLineas(resultado.visitados);
        return;
    }

    if (comando == "--test-operaciones") {
        Estacion estacionPrueba("Acatlan Plaza Central",
                                "Acatlan de Juarez",
                                "Secundaria",
                                "Nodo de prueba automatizada.");

        std::cout << "Insertar estacion nueva: "
                  << (grafo.insertarEstacion(estacionPrueba) ? "OK" : "FALLO")
                  << '\n';
        std::cout << "Insertar conexion nueva: "
                  << (grafo.insertarConexion("Acatlan Plaza Central", "Guadalajara Centro", 27) ? "OK" : "FALLO")
                  << '\n';
        std::cout << "Eliminar conexion: "
                  << (grafo.eliminarConexion("Acatlan Plaza Central", "Guadalajara Centro") ? "OK" : "FALLO")
                  << '\n';
        std::cout << "Eliminar estacion: "
                  << (grafo.eliminarEstacion("Acatlan Plaza Central") ? "OK" : "FALLO")
                  << '\n';
        return;
    }

    std::cout << "Uso de pruebas:\n";
    std::cout << "  BowserOS.exe --test-listado\n";
    std::cout << "  BowserOS.exe --test-mapa\n";
    std::cout << "  BowserOS.exe --test-conexiones-estacion \"Estacion\"\n";
    std::cout << "  BowserOS.exe --test-aisladas\n";
    std::cout << "  BowserOS.exe --test-dijkstra \"Origen\" \"Destino\"\n";
    std::cout << "  BowserOS.exe --test-operaciones\n";
}