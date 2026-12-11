#include "Animaciones.h"

#include "Colores.h"
#include "ConsolaUtils.h"

#include <iostream>
#include <vector>

namespace Animaciones {

namespace {
void mostrarAsciiGradual(const std::vector<std::string>& lineas, int pausaMs) {
    for (std::size_t i = 0; i < lineas.size(); ++i) {
        std::cout << lineas[i] << '\n' << std::flush;
        ConsolaUtils::pausarMilisegundos(pausaMs);
    }
}

void mostrarBarraInicio(const std::string& mensaje, int pasos, int pausaMs) {
    const int anchoBarra = 28;
    for (int i = 0; i <= pasos; ++i) {
        int llenos = (i * anchoBarra) / pasos;
        std::string barra = "[";
        for (int j = 0; j < anchoBarra; ++j) {
            barra += (j < llenos) ? "#" : ".";
        }
        barra += "]";
        int porcentaje = (i * 100) / pasos;
        std::cout << "\r" << mensaje << " " << barra << " " << porcentaje << "%" << std::flush;
        ConsolaUtils::pausarMilisegundos(pausaMs);
    }
    std::cout << '\n';
}

void spinnerCarga(const std::string& mensaje, int ciclos, int pausaMs) {
    const char frames[4] = {'|', '/', '-', '\\'};
    for (int i = 0; i < ciclos; ++i) {
        std::cout << "\r" << mensaje << " " << frames[i % 4] << std::flush;
        ConsolaUtils::pausarMilisegundos(pausaMs);
    }
    std::cout << "\r" << mensaje << " listo.      \n";
}
}

void escribirTextoGradual(const std::string& texto, int pausaMs) {
    for (std::size_t i = 0; i < texto.size(); ++i) {
        std::cout << texto[i] << std::flush;
        ConsolaUtils::pausarMilisegundos(pausaMs);
    }
}

void mostrarBootBowserOS() {
    ConsolaUtils::limpiarPantalla();

    std::vector<std::string> bowser;
    bowser.push_back("                         /\\");
    bowser.push_back("              __        /  \\        __");
    bowser.push_back("             /  \\______/ /\\ \\______/  \\");
    bowser.push_back("            /  /\\      /  __  \\      /\\ \\");
    bowser.push_back("           /__/  \\____/__/  \\__\\____/  \\_\\");
    bowser.push_back("              \\   B O W S E R   O S   /");
    bowser.push_back("               \\___  METRO NEXUS  ___/");
    bowser.push_back("                   \\__ JALISCO __/");
    bowser.push_back("                      \\________/");

    std::cout << Colores::AMARILLO;
    mostrarAsciiGradual(bowser, 60);
    ConsolaUtils::pausarMilisegundos(700);

    std::cout << "\n| ------------------ SKL ------------------ |\n";
    std::cout << "                     BOWSER OS v1.0\n";
    std::cout << "| ------------------ SKL ------------------ |\n";
    std::cout << Colores::CIAN;
    escribirTextoGradual("Iniciando sistema Metro Nexus Jalisco...\n", 8);
    mostrarBarraInicio("Cargando modulo principal", 24, 70);
    spinnerCarga("Sincronizando red estatal", 18, 60);
    spinnerCarga("Cargando estaciones centrales", 18, 55);
    spinnerCarga("Preparando algoritmo de navegacion", 18, 50);
    std::cout << Colores::RESET;
    ConsolaUtils::pausarMilisegundos(1200);
}

void transicionPanel(const std::vector<std::string>& lineas, int pausaMs) {
    ConsolaUtils::limpiarPantalla();
    for (std::size_t i = 0; i < lineas.size(); ++i) {
        std::cout << lineas[i] << '\n';
        ConsolaUtils::pausarMilisegundos(pausaMs);
    }
}

void animarDijkstra(const std::vector<std::string>& visitados) {
    std::cout << Colores::AMARILLO;
    escribirTextoGradual("Escaneando red estatal...\n", 10);
    std::cout << Colores::RESET;
    for (std::size_t i = 0; i < visitados.size(); ++i) {
        std::cout << Colores::CIAN << "Visitando: " << Colores::BLANCO
                  << visitados[i] << Colores::RESET << '\n';
        ConsolaUtils::pausarMilisegundos(280);
    }
}

}