#ifndef MENUINTERACTIVO_H
#define MENUINTERACTIVO_H

#include <string>
#include <vector>

class MenuInteractivo {
public:
    static int seleccionarOpcion(const std::string& titulo,
                                 const std::string& subtitulo,
                                 const std::vector<std::string>& opciones);
    static int seleccionarDesdeLista(const std::string& titulo,
                                     const std::vector<std::string>& opciones);
};

#endif