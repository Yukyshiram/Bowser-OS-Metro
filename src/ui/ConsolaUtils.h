#ifndef CONSOLAUTILS_H
#define CONSOLAUTILS_H

#include <string>
#include <vector>

enum class TeclaEspecial {
    Arriba,
    Abajo,
    Enter,
    Escape,
    Otra
};

namespace ConsolaUtils {
void habilitarANSI();
void limpiarPantalla();
void pausarMilisegundos(int milisegundos);
void pausarHastaEnter();
void ocultarCursor();
void mostrarCursor();
void dibujarMarco(const std::string& titulo, const std::vector<std::string>& lineas);
void dibujarCabecera(const std::string& titulo, const std::string& subtitulo);
TeclaEspecial leerTeclaEspecial();
}

#endif