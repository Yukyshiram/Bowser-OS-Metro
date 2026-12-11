#include "ConsolaUtils.h"

#include <conio.h>
#include <cstdlib>
#include <iostream>
#include <thread>
#include <windows.h>

namespace ConsolaUtils {

namespace {
std::string lineaSKL() {
    return "| ------------------ SKL ------------------ |";
}
}

void habilitarANSI() {
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    if (handle == INVALID_HANDLE_VALUE) {
        return;
    }

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    DWORD mode = 0;
    if (!GetConsoleMode(handle, &mode)) {
        return;
    }

    SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

void limpiarPantalla() {
    std::system("cls");
}

void pausarMilisegundos(int milisegundos) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milisegundos));
}

void pausarHastaEnter() {
    std::cout << "\nPresiona Enter para continuar...";
    std::cin.get();
}

void ocultarCursor() {
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(handle, &info);
}

void mostrarCursor() {
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 20;
    info.bVisible = TRUE;
    SetConsoleCursorInfo(handle, &info);
}

void dibujarMarco(const std::string& titulo, const std::vector<std::string>& lineas) {
    std::cout << lineaSKL() << '\n';
    std::cout << titulo << '\n';
    std::cout << lineaSKL() << '\n';
    for (std::size_t i = 0; i < lineas.size(); ++i) {
        std::cout << lineas[i] << '\n';
    }
    std::cout << lineaSKL() << '\n';
}

void dibujarCabecera(const std::string& titulo, const std::string& subtitulo) {
    std::cout << lineaSKL() << '\n';
    std::cout << titulo << '\n';
    std::cout << subtitulo << '\n';
    std::cout << lineaSKL() << "\n\n";
}

TeclaEspecial leerTeclaEspecial() {
    int tecla = _getch();

    if (tecla == 224 || tecla == 0) {
        int especial = _getch();
        if (especial == 72) {
            return TeclaEspecial::Arriba;
        }
        if (especial == 80) {
            return TeclaEspecial::Abajo;
        }
    }

    if (tecla == 13) {
        return TeclaEspecial::Enter;
    }

    if (tecla == 27) {
        return TeclaEspecial::Escape;
    }

    return TeclaEspecial::Otra;
}

}