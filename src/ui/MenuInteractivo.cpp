#include "MenuInteractivo.h"

#include "Colores.h"
#include "ConsolaUtils.h"

#include <iostream>

namespace {
void imprimirOpciones(const std::string& titulo,
                      const std::string& subtitulo,
                      const std::vector<std::string>& opciones,
                      int seleccion) {
    ConsolaUtils::limpiarPantalla();
    std::cout << Colores::AMARILLO;
    ConsolaUtils::dibujarCabecera(titulo, subtitulo);
    std::cout << Colores::RESET;

    for (std::size_t i = 0; i < opciones.size(); ++i) {
        if (static_cast<int>(i) == seleccion) {
            std::cout << Colores::VERDE << "> " << opciones[i] << Colores::RESET << '\n';
        } else {
            std::cout << "  " << opciones[i] << '\n';
        }
    }

    std::cout << "\nUsa flechas, Enter para seleccionar y Esc para volver.\n";
}
}

int MenuInteractivo::seleccionarOpcion(const std::string& titulo,
                                       const std::string& subtitulo,
                                       const std::vector<std::string>& opciones) {
    if (opciones.empty()) {
        return -1;
    }

    int seleccion = 0;
    while (true) {
        imprimirOpciones(titulo, subtitulo, opciones, seleccion);
        TeclaEspecial tecla = ConsolaUtils::leerTeclaEspecial();

        if (tecla == TeclaEspecial::Arriba) {
            seleccion = (seleccion - 1 + static_cast<int>(opciones.size())) % static_cast<int>(opciones.size());
        } else if (tecla == TeclaEspecial::Abajo) {
            seleccion = (seleccion + 1) % static_cast<int>(opciones.size());
        } else if (tecla == TeclaEspecial::Enter) {
            return seleccion;
        } else if (tecla == TeclaEspecial::Escape) {
            return -1;
        }
    }
}

int MenuInteractivo::seleccionarDesdeLista(const std::string& titulo,
                                           const std::vector<std::string>& opciones) {
    return seleccionarOpcion(titulo, "Seleccion de estaciones", opciones);
}