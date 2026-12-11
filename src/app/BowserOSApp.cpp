#include "BowserOSApp.h"

#include "../ui/Animaciones.h"
#include "../ui/Colores.h"
#include "../ui/ConsolaUtils.h"
#include "../ui/MenuInteractivo.h"

#include <iostream>
#include <limits>
#include <sstream>
#include <vector>

BowserOSApp::BowserOSApp()
    : enEjecucion(true) {
    grafo.cargarDatosIniciales();
}

std::string BowserOSApp::leerTextoNoVacio(const std::string& mensaje) {
    std::string texto;
    do {
        std::cout << mensaje;
        std::getline(std::cin, texto);
    } while (texto.empty());
    return texto;
}

int BowserOSApp::leerEnteroPositivo(const std::string& mensaje) {
    int valor;
    while (true) {
        std::cout << mensaje;
        if (std::cin >> valor && valor > 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return valor;
        }

        std::cout << Colores::ROJO << "Debes escribir un numero entero positivo.\n" << Colores::RESET;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int BowserOSApp::seleccionarEstacion(const std::string& titulo, const std::vector<std::string>& estaciones) {
    return MenuInteractivo::seleccionarDesdeLista(titulo, estaciones);
}

std::vector<std::string> BowserOSApp::obtenerDestinosDisponibles(const std::string& estacionExcluida) const {
    std::vector<std::string> estaciones = grafo.obtenerNombresEstaciones();
    std::vector<std::string> destinos;

    for (std::size_t i = 0; i < estaciones.size(); ++i) {
        if (estaciones[i] != estacionExcluida) {
            destinos.push_back(estaciones[i]);
        }
    }

    return destinos;
}

void BowserOSApp::mostrarMensaje(const std::string& titulo,
                                 const std::string& mensaje,
                                 const std::string& color) {
    ConsolaUtils::limpiarPantalla();
    std::cout << color;
    ConsolaUtils::dibujarMarco(titulo, std::vector<std::string>(1, mensaje));
    std::cout << Colores::RESET;
    ConsolaUtils::pausarHastaEnter();
}

void BowserOSApp::mostrarResultadoRuta(const std::string& titulo,
                                       const std::string& origen,
                                       const std::string& destino,
                                       const RutaResultado& resultado,
                                       bool incluirVisitados) {
    std::vector<std::string> panel;
    panel.push_back("Origen: " + origen);
    panel.push_back("Destino: " + destino);
    panel.push_back("");
    panel.push_back("Ruta minima encontrada:");

    for (std::size_t i = 0; i < resultado.ruta.size(); ++i) {
        panel.push_back((i == 0 ? "" : " -> ") + resultado.ruta[i]);
    }

    panel.push_back("");
    panel.push_back("Detalle por tramo:");
    if (resultado.detalleTramos.empty()) {
        panel.push_back("La ruta inicia y termina en la misma estacion.");
    } else {
        for (std::size_t i = 0; i < resultado.detalleTramos.size(); ++i) {
            panel.push_back(resultado.detalleTramos[i]);
        }
    }

    std::ostringstream lineaPeso;
    lineaPeso << "Tiempo total: " << resultado.pesoTotal << " minutos";
    panel.push_back("");
    panel.push_back(lineaPeso.str());

    if (incluirVisitados) {
        std::ostringstream lineaVisitados;
        lineaVisitados << "Vertices visitados: " << resultado.visitados.size();
        panel.push_back(lineaVisitados.str());
    }

    std::cout << Colores::VERDE;
    ConsolaUtils::dibujarMarco(titulo, panel);
    std::cout << Colores::RESET;
    ConsolaUtils::pausarHastaEnter();
}

void BowserOSApp::mostrarEstaciones() {
    ConsolaUtils::limpiarPantalla();
    std::cout << Colores::CIAN;
    ConsolaUtils::dibujarMarco("ESTACIONES REGISTRADAS", grafo.obtenerResumenEstaciones());
    std::cout << Colores::RESET;
    ConsolaUtils::pausarHastaEnter();
}

void BowserOSApp::mostrarConexiones() {
    ConsolaUtils::limpiarPantalla();
    std::cout << Colores::AMARILLO;
    ConsolaUtils::dibujarMarco("CONEXIONES ACTIVAS", grafo.obtenerResumenConexiones());
    std::cout << Colores::RESET;
    ConsolaUtils::pausarHastaEnter();
}

void BowserOSApp::mostrarMapaCompleto() {
    ConsolaUtils::limpiarPantalla();
    std::cout << Colores::MAGENTA;
    ConsolaUtils::dibujarMarco("MAPA DETALLADO DE METRO NEXUS JALISCO", grafo.obtenerMapaDetallado());
    std::cout << Colores::RESET;
    ConsolaUtils::pausarHastaEnter();
}

void BowserOSApp::mostrarConexionesDeEstacion() {
    std::vector<std::string> nombres = grafo.obtenerNombresEstaciones();
    int seleccion = seleccionarEstacion("Ver conexiones de estacion", nombres);
    if (seleccion == -1) {
        return;
    }

    ConsolaUtils::limpiarPantalla();
    std::cout << Colores::CIAN;
    ConsolaUtils::dibujarMarco("CONEXIONES DE " + nombres[seleccion],
                               grafo.obtenerConexionesDeEstacion(nombres[seleccion]));
    std::cout << Colores::RESET;
    ConsolaUtils::pausarHastaEnter();
}

void BowserOSApp::conectarEstacionAislada() {
    std::vector<std::string> aisladas = grafo.obtenerEstacionesAisladas();

    if (aisladas.empty()) {
        mostrarMensaje("SIN ESTACIONES AISLADAS", "Todas las estaciones tienen al menos una conexion.", Colores::VERDE);
        return;
    }

    int aisladaSeleccion = seleccionarEstacion("Selecciona estacion aislada", aisladas);
    if (aisladaSeleccion == -1) {
        return;
    }

    std::vector<std::string> destinos = obtenerDestinosDisponibles(aisladas[aisladaSeleccion]);

    int destinoSeleccion = seleccionarEstacion("Conectar con estacion", destinos);
    if (destinoSeleccion == -1) {
        return;
    }

    ConsolaUtils::limpiarPantalla();
    ConsolaUtils::dibujarCabecera("BOWSER OS", "Conectar estacion aislada");
    std::cout << "Origen : " << aisladas[aisladaSeleccion] << '\n';
    std::cout << "Destino: " << destinos[destinoSeleccion] << "\n\n";
    int peso = leerEnteroPositivo("Tiempo estimado en minutos: ");

    if (grafo.insertarConexion(aisladas[aisladaSeleccion], destinos[destinoSeleccion], peso)) {
        mostrarMensaje("ESTACION CONECTADA", "La estacion aislada ya forma parte de la red.", Colores::VERDE);
    } else {
        mostrarMensaje("CONEXION NO CREADA", "No se pudo crear la conexion solicitada.", Colores::ROJO);
    }
}

void BowserOSApp::ejecutarDemoGuiada() {
    std::string origen = "Guadalajara Centro";
    std::string destino = "Chapala Plaza Central";

    ConsolaUtils::limpiarPantalla();
    ConsolaUtils::dibujarCabecera("MODO DEMO GUIADO", origen + " -> " + destino);
    RutaResultado resultado = grafo.calcularRutaMinima(origen, destino);

    if (!resultado.encontrada) {
        mostrarMensaje("DEMO NO DISPONIBLE", resultado.mensaje, Colores::ROJO);
        return;
    }

    Animaciones::animarDijkstra(resultado.visitados);
    std::cout << '\n';

    mostrarResultadoRuta("DEMO FINALIZADA", origen, destino, resultado, false);
}

void BowserOSApp::crearEstacion() {
    ConsolaUtils::limpiarPantalla();
    ConsolaUtils::dibujarCabecera("BOWSER OS", "Crear nueva estacion");

    std::string nombre = leerTextoNoVacio("Nombre de la estacion: ");
    std::string municipio = leerTextoNoVacio("Municipio: ");
    std::string tipo = leerTextoNoVacio("Tipo (Central/Secundaria/Terminal/Interconexion): ");
    std::string descripcion = leerTextoNoVacio("Descripcion corta: ");

    if (!grafo.insertarEstacion(Estacion(nombre, municipio, tipo, descripcion))) {
        mostrarMensaje("OPERACION CANCELADA", "No se pudo crear la estacion. Verifica duplicados.", Colores::ROJO);
        return;
    }

    std::vector<std::string> opcionesConexion;
    opcionesConexion.push_back("Conectarla ahora con otra estacion");
    opcionesConexion.push_back("Dejarla sin conexion por ahora");

    int decision = MenuInteractivo::seleccionarOpcion("ESTACION CREADA", nombre, opcionesConexion);
    if (decision != 0) {
        mostrarMensaje("ESTACION CREADA SIN CONEXIONES", "La estacion existe, pero Dijkstra no podra llegar a ella hasta conectarla.", Colores::AMARILLO);
        return;
    }

    std::vector<std::string> destinos = obtenerDestinosDisponibles(nombre);

    int destinoSeleccion = seleccionarEstacion("Conectar nueva estacion con", destinos);
    if (destinoSeleccion == -1) {
        mostrarMensaje("ESTACION CREADA SIN CONEXIONES", "La estacion quedo aislada. Puedes conectarla desde el menu.", Colores::AMARILLO);
        return;
    }

    ConsolaUtils::limpiarPantalla();
    ConsolaUtils::dibujarCabecera("BOWSER OS", "Tiempo de conexion");
    int peso = leerEnteroPositivo("Tiempo estimado en minutos: ");

    if (grafo.insertarConexion(nombre, destinos[destinoSeleccion], peso)) {
        mostrarMensaje("ESTACION CONECTADA", "La estacion fue registrada y conectada correctamente.", Colores::VERDE);
    } else {
        mostrarMensaje("ESTACION CREADA", "La estacion existe, pero no se pudo crear la conexion.", Colores::AMARILLO);
    }
}

void BowserOSApp::crearConexion() {
    std::vector<std::string> nombres = grafo.obtenerNombresEstaciones();

    int origenSeleccion = seleccionarEstacion("Crear conexion: estacion origen", nombres);
    if (origenSeleccion == -1) {
        return;
    }

    int destinoSeleccion = seleccionarEstacion("Crear conexion: estacion destino", nombres);
    if (destinoSeleccion == -1) {
        return;
    }

    ConsolaUtils::limpiarPantalla();
    ConsolaUtils::dibujarCabecera("BOWSER OS", "Crear nueva conexion");
    std::cout << "Origen : " << nombres[origenSeleccion] << '\n';
    std::cout << "Destino: " << nombres[destinoSeleccion] << "\n\n";
    int peso = leerEnteroPositivo("Tiempo estimado en minutos: ");

    if (grafo.insertarConexion(nombres[origenSeleccion], nombres[destinoSeleccion], peso)) {
        mostrarMensaje("CONEXION CREADA", "La conexion fue agregada correctamente.", Colores::VERDE);
    } else {
        if (origenSeleccion == destinoSeleccion) {
            mostrarMensaje("CONEXION INVALIDA", "No puedes conectar una estacion consigo misma.", Colores::ROJO);
        } else {
            mostrarMensaje("CONEXION DUPLICADA", "Esa conexion ya existe o los datos no son validos.", Colores::ROJO);
        }
    }
}

void BowserOSApp::eliminarEstacion() {
    std::vector<std::string> nombres = grafo.obtenerNombresEstaciones();
    int seleccion = seleccionarEstacion("Eliminar estacion", nombres);
    if (seleccion == -1) {
        return;
    }

    if (grafo.eliminarEstacion(nombres[seleccion])) {
        mostrarMensaje("ESTACION ELIMINADA", "La estacion fue eliminada del sistema.", Colores::VERDE);
    } else {
        mostrarMensaje("OPERACION CANCELADA", "No se pudo eliminar la estacion.", Colores::ROJO);
    }
}

void BowserOSApp::eliminarConexion() {
    std::vector<std::string> nombres = grafo.obtenerNombresEstaciones();
    int origenSeleccion = seleccionarEstacion("Eliminar conexion: estacion origen", nombres);
    if (origenSeleccion == -1) {
        return;
    }

    int destinoSeleccion = seleccionarEstacion("Eliminar conexion: estacion destino", nombres);
    if (destinoSeleccion == -1) {
        return;
    }

    if (grafo.eliminarConexion(nombres[origenSeleccion], nombres[destinoSeleccion])) {
        mostrarMensaje("CONEXION ELIMINADA", "La conexion fue eliminada correctamente.", Colores::VERDE);
    } else {
        mostrarMensaje("OPERACION CANCELADA", "No se encontro la conexion solicitada.", Colores::ROJO);
    }
}

void BowserOSApp::calcularRutaMinima(bool modoDemostracion) {
    std::vector<std::string> nombres = grafo.obtenerNombresEstaciones();
    int origenSeleccion = seleccionarEstacion("Selecciona estacion origen", nombres);
    if (origenSeleccion == -1) {
        return;
    }

    int destinoSeleccion = seleccionarEstacion("Selecciona estacion destino", nombres);
    if (destinoSeleccion == -1) {
        return;
    }

    ConsolaUtils::limpiarPantalla();
    ConsolaUtils::dibujarCabecera("METRO NEXUS JALISCO", "Calculando ruta optima");

    RutaResultado resultado = grafo.calcularRutaMinima(nombres[origenSeleccion], nombres[destinoSeleccion]);
    if (!resultado.encontrada) {
        mostrarMensaje("RUTA NO DISPONIBLE", resultado.mensaje + " Revisa si alguna estacion esta aislada.", Colores::ROJO);
        return;
    }

    if (modoDemostracion) {
        Animaciones::animarDijkstra(resultado.visitados);
        std::cout << '\n';
    }

    mostrarResultadoRuta("RUTA OPTIMA ENCONTRADA",
                         nombres[origenSeleccion],
                         nombres[destinoSeleccion],
                         resultado,
                         true);
}

void BowserOSApp::mostrarMenuPrincipal() {
    std::vector<std::string> opciones;
    opciones.push_back("Ver estaciones registradas");
    opciones.push_back("Ver conexiones activas");
    opciones.push_back("Ver conexiones de una estacion");
    opciones.push_back("Conectar estacion aislada");
    opciones.push_back("Modo demo guiado");
    opciones.push_back("Ver mapa detallado");
    opciones.push_back("Crear estacion");
    opciones.push_back("Crear conexion");
    opciones.push_back("Eliminar estacion");
    opciones.push_back("Eliminar conexion");
    opciones.push_back("Calcular ruta minima");
    opciones.push_back("Modo demostracion de Dijkstra");
    opciones.push_back("Salir del sistema");

    int opcion = MenuInteractivo::seleccionarOpcion("BOWSER OS v1.0", "Metro Nexus Jalisco", opciones);

    switch (opcion) {
    case 0: mostrarEstaciones(); break;
    case 1: mostrarConexiones(); break;
    case 2: mostrarConexionesDeEstacion(); break;
    case 3: conectarEstacionAislada(); break;
    case 4: ejecutarDemoGuiada(); break;
    case 5: mostrarMapaCompleto(); break;
    case 6: crearEstacion(); break;
    case 7: crearConexion(); break;
    case 8: eliminarEstacion(); break;
    case 9: eliminarConexion(); break;
    case 10: calcularRutaMinima(false); break;
    case 11: calcularRutaMinima(true); break;
    case 12:
    case -1:
        enEjecucion = false;
        break;
    default:
        break;
    }
}

void BowserOSApp::ejecutar() {
    ConsolaUtils::habilitarANSI();
    ConsolaUtils::ocultarCursor();
    Animaciones::mostrarBootBowserOS();

    std::vector<std::string> panelInicio;
    panelInicio.push_back("Modulo activo: Metro Nexus Jalisco");
    panelInicio.push_back("Red base cargada correctamente.");
    panelInicio.push_back("Usa las flechas para navegar por el sistema.");
    ConsolaUtils::pausarMilisegundos(500);
    Animaciones::transicionPanel(panelInicio, 180);
    ConsolaUtils::pausarMilisegundos(900);

    while (enEjecucion) {
        mostrarMenuPrincipal();
    }

    ConsolaUtils::mostrarCursor();
    ConsolaUtils::limpiarPantalla();
    std::cout << Colores::AMARILLO;
    ConsolaUtils::dibujarMarco("CIERRE DE BOWSER OS",
                               std::vector<std::string>(1, "Sistema finalizado. Gracias por usar Metro Nexus Jalisco."));
    std::cout << Colores::RESET;
}