#ifndef ANIMACIONES_H
#define ANIMACIONES_H

#include <string>
#include <vector>

namespace Animaciones {
void escribirTextoGradual(const std::string& texto, int pausaMs);
void mostrarBootBowserOS();
void transicionPanel(const std::vector<std::string>& lineas, int pausaMs);
void animarDijkstra(const std::vector<std::string>& visitados);
}

#endif