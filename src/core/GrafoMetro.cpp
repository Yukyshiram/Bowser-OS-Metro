#include "GrafoMetro.h"

#include <algorithm>
#include <limits>
#include <queue>
#include <sstream>

namespace {
const int INFINITO = std::numeric_limits<int>::max();

std::vector<std::string> dividirTexto(const std::string& texto, std::size_t anchoMaximo) {
    std::vector<std::string> lineas;
    std::istringstream flujo(texto);
    std::string palabra;
    std::string lineaActual;

    while (flujo >> palabra) {
        if (lineaActual.empty()) {
            lineaActual = palabra;
        } else if (lineaActual.size() + 1 + palabra.size() <= anchoMaximo) {
            lineaActual += " " + palabra;
        } else {
            lineas.push_back(lineaActual);
            lineaActual = palabra;
        }
    }

    if (!lineaActual.empty()) {
        lineas.push_back(lineaActual);
    }

    if (lineas.empty()) {
        lineas.push_back("");
    }

    return lineas;
}
}

int GrafoMetro::buscarIndiceEstacion(const std::string& nombreEstacion) const {
    for (std::size_t i = 0; i < estaciones.size(); ++i) {
        if (estaciones[i].getNombreEstacion() == nombreEstacion) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool GrafoMetro::existeConexion(int origen, int destino) const {
    if (origen < 0 || destino < 0 ||
        origen >= static_cast<int>(listaAdyacencia.size()) ||
        destino >= static_cast<int>(listaAdyacencia.size())) {
        return false;
    }

    for (std::size_t i = 0; i < listaAdyacencia[origen].size(); ++i) {
        if (listaAdyacencia[origen][i].first == destino) {
            return true;
        }
    }
    return false;
}

bool GrafoMetro::insertarEstacion(const Estacion& estacion) {
    if (estacion.getNombreEstacion().empty() || existeEstacion(estacion.getNombreEstacion())) {
        return false;
    }

    estaciones.push_back(estacion);
    listaAdyacencia.push_back(std::vector<std::pair<int, int> >());
    return true;
}

bool GrafoMetro::insertarConexion(const std::string& origen, const std::string& destino, int minutos) {
    int indiceOrigen = buscarIndiceEstacion(origen);
    int indiceDestino = buscarIndiceEstacion(destino);

    if (indiceOrigen == -1 || indiceDestino == -1 || indiceOrigen == indiceDestino || minutos <= 0) {
        return false;
    }

    if (existeConexion(indiceOrigen, indiceDestino)) {
        return false;
    }

    listaAdyacencia[indiceOrigen].push_back(std::make_pair(indiceDestino, minutos));
    listaAdyacencia[indiceDestino].push_back(std::make_pair(indiceOrigen, minutos));
    return true;
}

bool GrafoMetro::eliminarEstacion(const std::string& nombreEstacion) {
    int indice = buscarIndiceEstacion(nombreEstacion);
    if (indice == -1) {
        return false;
    }

    estaciones.erase(estaciones.begin() + indice);
    listaAdyacencia.erase(listaAdyacencia.begin() + indice);

    for (std::size_t i = 0; i < listaAdyacencia.size(); ++i) {
        for (std::size_t j = 0; j < listaAdyacencia[i].size();) {
            if (listaAdyacencia[i][j].first == indice) {
                listaAdyacencia[i].erase(listaAdyacencia[i].begin() + j);
            } else {
                if (listaAdyacencia[i][j].first > indice) {
                    listaAdyacencia[i][j].first--;
                }
                ++j;
            }
        }
    }

    return true;
}

bool GrafoMetro::eliminarConexion(const std::string& origen, const std::string& destino) {
    int indiceOrigen = buscarIndiceEstacion(origen);
    int indiceDestino = buscarIndiceEstacion(destino);

    if (indiceOrigen == -1 || indiceDestino == -1 || !existeConexion(indiceOrigen, indiceDestino)) {
        return false;
    }

    for (std::size_t i = 0; i < listaAdyacencia[indiceOrigen].size(); ++i) {
        if (listaAdyacencia[indiceOrigen][i].first == indiceDestino) {
            listaAdyacencia[indiceOrigen].erase(listaAdyacencia[indiceOrigen].begin() + i);
            break;
        }
    }

    for (std::size_t i = 0; i < listaAdyacencia[indiceDestino].size(); ++i) {
        if (listaAdyacencia[indiceDestino][i].first == indiceOrigen) {
            listaAdyacencia[indiceDestino].erase(listaAdyacencia[indiceDestino].begin() + i);
            break;
        }
    }

    return true;
}

bool GrafoMetro::existeEstacion(const std::string& nombreEstacion) const {
    return buscarIndiceEstacion(nombreEstacion) != -1;
}

std::vector<std::string> GrafoMetro::obtenerNombresEstaciones() const {
    std::vector<std::string> nombres;
    for (std::size_t i = 0; i < estaciones.size(); ++i) {
        nombres.push_back(estaciones[i].getNombreEstacion());
    }
    return nombres;
}

std::vector<std::string> GrafoMetro::obtenerResumenEstaciones() const {
    std::vector<std::string> resumen;

    for (std::size_t i = 0; i < estaciones.size(); ++i) {
        std::ostringstream encabezado;
        encabezado << "[" << i + 1 << "] " << estaciones[i].getNombreEstacion();
        resumen.push_back(encabezado.str());
        resumen.push_back("   Municipio   : " + estaciones[i].getMunicipio());
        resumen.push_back("   Tipo        : " + estaciones[i].getTipo());

        std::vector<std::string> descripcion = dividirTexto(estaciones[i].getDescripcion(), 46);
        resumen.push_back("   Descripcion : " + descripcion[0]);
        for (std::size_t j = 1; j < descripcion.size(); ++j) {
            resumen.push_back("                 " + descripcion[j]);
        }

        if (i + 1 < estaciones.size()) {
            resumen.push_back("------------------------------------------------------------");
        }
    }

    if (resumen.empty()) {
        resumen.push_back("No hay estaciones registradas.");
    }
    return resumen;
}

std::vector<std::string> GrafoMetro::obtenerResumenConexiones() const {
    std::vector<std::string> resumen;

    for (std::size_t i = 0; i < listaAdyacencia.size(); ++i) {
        for (std::size_t j = 0; j < listaAdyacencia[i].size(); ++j) {
            int vecino = listaAdyacencia[i][j].first;
            int peso = listaAdyacencia[i][j].second;

            if (static_cast<int>(i) < vecino) {
                std::ostringstream linea;
                linea << estaciones[i].getNombreEstacion()
                      << " <-> " << estaciones[vecino].getNombreEstacion()
                      << " (" << peso << " min)";
                resumen.push_back(linea.str());
            }
        }
    }

    if (resumen.empty()) {
        resumen.push_back("No hay conexiones activas.");
    }
    return resumen;
}

std::vector<std::string> GrafoMetro::obtenerMapaDetallado() const {
    std::vector<std::string> mapa;

    if (estaciones.empty()) {
        mapa.push_back("La red esta vacia.");
        return mapa;
    }

    for (std::size_t i = 0; i < estaciones.size(); ++i) {
        mapa.push_back(estaciones[i].getNombreEstacion() + ":");

        if (listaAdyacencia[i].empty()) {
            mapa.push_back("   Sin conexiones.");
        } else {
            for (std::size_t j = 0; j < listaAdyacencia[i].size(); ++j) {
                int vecino = listaAdyacencia[i][j].first;
                int peso = listaAdyacencia[i][j].second;
                std::ostringstream linea;
                linea << "   -> " << estaciones[vecino].getNombreEstacion()
                      << " (" << peso << " min)";
                mapa.push_back(linea.str());
            }
        }
        mapa.push_back("");
    }
    return mapa;
}

std::vector<std::string> GrafoMetro::obtenerConexionesDeEstacion(const std::string& nombreEstacion) const {
    std::vector<std::string> conexiones;
    int indice = buscarIndiceEstacion(nombreEstacion);

    if (indice == -1) {
        conexiones.push_back("La estacion no existe.");
        return conexiones;
    }

    if (listaAdyacencia[indice].empty()) {
        conexiones.push_back("Esta estacion no tiene conexiones registradas.");
        return conexiones;
    }

    for (std::size_t i = 0; i < listaAdyacencia[indice].size(); ++i) {
        int vecino = listaAdyacencia[indice][i].first;
        int peso = listaAdyacencia[indice][i].second;
        std::ostringstream linea;
        linea << nombreEstacion << " -> "
              << estaciones[vecino].getNombreEstacion()
              << " (" << peso << " min)";
        conexiones.push_back(linea.str());
    }

    return conexiones;
}

std::vector<std::string> GrafoMetro::obtenerEstacionesAisladas() const {
    std::vector<std::string> aisladas;

    for (std::size_t i = 0; i < estaciones.size(); ++i) {
        if (listaAdyacencia[i].empty()) {
            aisladas.push_back(estaciones[i].getNombreEstacion());
        }
    }

    return aisladas;
}

RutaResultado GrafoMetro::calcularRutaMinima(const std::string& origen, const std::string& destino) const {
    RutaResultado resultado;
    int inicio = buscarIndiceEstacion(origen);
    int fin = buscarIndiceEstacion(destino);

    if (inicio == -1 || fin == -1) {
        resultado.mensaje = "La estacion origen o destino no existe.";
        return resultado;
    }

    std::vector<int> distancia(estaciones.size(), INFINITO);
    std::vector<int> previo(estaciones.size(), -1);
    std::vector<bool> visitado(estaciones.size(), false);
    typedef std::pair<int, int> NodoDistancia;
    std::priority_queue<NodoDistancia, std::vector<NodoDistancia>, std::greater<NodoDistancia> > cola;

    distancia[inicio] = 0;
    cola.push(std::make_pair(0, inicio));

    while (!cola.empty()) {
        int distanciaActual = cola.top().first;
        int actual = cola.top().second;
        cola.pop();

        if (visitado[actual]) {
            continue;
        }

        visitado[actual] = true;
        resultado.visitados.push_back(estaciones[actual].getNombreEstacion());

        if (actual == fin) {
            break;
        }

        for (std::size_t i = 0; i < listaAdyacencia[actual].size(); ++i) {
            int vecino = listaAdyacencia[actual][i].first;
            int peso = listaAdyacencia[actual][i].second;

            if (!visitado[vecino] && distanciaActual + peso < distancia[vecino]) {
                distancia[vecino] = distanciaActual + peso;
                previo[vecino] = actual;
                cola.push(std::make_pair(distancia[vecino], vecino));
            }
        }
    }

    if (distancia[fin] == INFINITO) {
        resultado.mensaje = "No existe una ruta disponible entre esas estaciones.";
        return resultado;
    }

    std::vector<int> rutaIndices;
    for (int actual = fin; actual != -1; actual = previo[actual]) {
        rutaIndices.push_back(actual);
    }
    std::reverse(rutaIndices.begin(), rutaIndices.end());

    for (std::size_t i = 0; i < rutaIndices.size(); ++i) {
        resultado.ruta.push_back(estaciones[rutaIndices[i]].getNombreEstacion());
    }

    for (std::size_t i = 0; i + 1 < rutaIndices.size(); ++i) {
        int actual = rutaIndices[i];
        int siguiente = rutaIndices[i + 1];
        int pesoTramo = -1;

        for (std::size_t j = 0; j < listaAdyacencia[actual].size(); ++j) {
            if (listaAdyacencia[actual][j].first == siguiente) {
                pesoTramo = listaAdyacencia[actual][j].second;
                break;
            }
        }

        std::ostringstream tramo;
        tramo << estaciones[actual].getNombreEstacion()
              << " -> " << estaciones[siguiente].getNombreEstacion()
              << " (" << pesoTramo << " min)";
        resultado.detalleTramos.push_back(tramo.str());
    }

    resultado.encontrada = true;
    resultado.pesoTotal = distancia[fin];
    resultado.mensaje = "Ruta encontrada correctamente.";
    return resultado;
}

void GrafoMetro::cargarDatosIniciales() {
    if (!estaciones.empty()) {
        return;
    }

    insertarEstacion(Estacion("Guadalajara Centro", "Guadalajara", "Central",
                              "Nodo base del sistema en la plaza central de Guadalajara."));
    insertarEstacion(Estacion("Zapopan Plaza Central", "Zapopan", "Central",
                              "Estacion central del corredor poniente."));
    insertarEstacion(Estacion("Tlaquepaque Plaza Central", "San Pedro Tlaquepaque", "Central",
                              "Nodo cultural conectado con el sector oriente."));
    insertarEstacion(Estacion("Tonala Plaza Central", "Tonala", "Central",
                              "Estacion de enlace con la ruta artesanal del oriente."));
    insertarEstacion(Estacion("Tlajomulco Plaza Central", "Tlajomulco de Zuniga", "Central",
                              "Terminal sur conectada con el corredor laguna."));
    insertarEstacion(Estacion("Chapala Plaza Central", "Chapala", "Central",
                              "Nodo turistico y lacustre del sistema."));
    insertarEstacion(Estacion("El Salto Plaza Central", "El Salto", "Interconexion",
                              "Punto industrial de paso hacia el sureste."));
    insertarEstacion(Estacion("Juanacatlan Plaza Central", "Juanacatlan", "Secundaria",
                              "Parada intermedia del corredor hacia Chapala."));
    insertarEstacion(Estacion("Ixtlahuacan Plaza Central", "Ixtlahuacan de los Membrillos", "Secundaria",
                              "Estacion regional vinculada con Tlajomulco y El Salto."));
    insertarEstacion(Estacion("Tala Plaza Central", "Tala", "Secundaria",
                              "Nodo del corredor poniente rumbo a Tequila."));
    insertarEstacion(Estacion("Tequila Plaza Central", "Tequila", "Terminal",
                              "Terminal turistica del corredor agavero."));
    insertarEstacion(Estacion("Puerto Vallarta Plaza Central", "Puerto Vallarta", "Terminal",
                              "Nodo costero de largo alcance para la red estatal."));

    insertarConexion("Guadalajara Centro", "Zapopan Plaza Central", 12);
    insertarConexion("Guadalajara Centro", "Tlaquepaque Plaza Central", 10);
    insertarConexion("Guadalajara Centro", "Tonala Plaza Central", 18);
    insertarConexion("Guadalajara Centro", "Tlajomulco Plaza Central", 25);
    insertarConexion("Guadalajara Centro", "El Salto Plaza Central", 22);
    insertarConexion("Guadalajara Centro", "Puerto Vallarta Plaza Central", 180);
    insertarConexion("Zapopan Plaza Central", "Tala Plaza Central", 28);
    insertarConexion("Zapopan Plaza Central", "Tequila Plaza Central", 55);
    insertarConexion("Zapopan Plaza Central", "Tlaquepaque Plaza Central", 17);
    insertarConexion("Zapopan Plaza Central", "Tonala Plaza Central", 26);
    insertarConexion("Tlaquepaque Plaza Central", "El Salto Plaza Central", 12);
    insertarConexion("Tlaquepaque Plaza Central", "Tonala Plaza Central", 15);
    insertarConexion("Tlaquepaque Plaza Central", "Tlajomulco Plaza Central", 19);
    insertarConexion("Tonala Plaza Central", "Juanacatlan Plaza Central", 14);
    insertarConexion("Tonala Plaza Central", "Chapala Plaza Central", 32);
    insertarConexion("Tonala Plaza Central", "El Salto Plaza Central", 21);
    insertarConexion("Tlajomulco Plaza Central", "Chapala Plaza Central", 30);
    insertarConexion("Tlajomulco Plaza Central", "Ixtlahuacan Plaza Central", 18);
    insertarConexion("Tlajomulco Plaza Central", "El Salto Plaza Central", 24);
    insertarConexion("Chapala Plaza Central", "Juanacatlan Plaza Central", 20);
    insertarConexion("Chapala Plaza Central", "Ixtlahuacan Plaza Central", 16);
    insertarConexion("El Salto Plaza Central", "Ixtlahuacan Plaza Central", 15);
    insertarConexion("El Salto Plaza Central", "Juanacatlan Plaza Central", 11);
    insertarConexion("Tala Plaza Central", "Tequila Plaza Central", 35);
    insertarConexion("Tequila Plaza Central", "Puerto Vallarta Plaza Central", 140);
} 