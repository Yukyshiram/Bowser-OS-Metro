# Bowser OS - Metro Nexus Jalisco

Proyecto de **Estructuras de Datos** hecho en C++ para el ciclo **2026-A**. El programa simula una red de metro inspirada en municipios de Jalisco. Puedes editar las estaciones y sus conexiones, elegir dos estaciones y calcular cuál es el trayecto de menor tiempo.

## Qué puedes hacer

- Consultar las 12 estaciones iniciales, sus 25 conexiones y el mapa en forma de lista de adyacencia.
- Agregar o eliminar estaciones y conexiones. Cada conexión funciona en ambos sentidos y tiene un tiempo estimado en minutos.
- Calcular una ruta con Dijkstra y ver las estaciones del trayecto, el tiempo por tramo y el total.
- Ver una demostración animada del orden en que Dijkstra visita las estaciones.

La red es ficticia y los cambios que hagas se mantienen durante la sesión. Cada vez que abres el programa se carga la red inicial.

## Cómo compilar y ejecutar

Necesitas Windows, PowerShell y `g++` con soporte para C++17. Desde la carpeta del proyecto, ejecuta:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic `
    src/main.cpp `
    src/core/Estacion.cpp src/core/GrafoMetro.cpp `
    src/ui/ConsolaUtils.cpp src/ui/Animaciones.cpp src/ui/MenuInteractivo.cpp `
    src/app/BowserOSApp.cpp src/app/ModoPrueba.cpp `
    -o BowserOS.exe

.\BowserOS.exe
```

Usa **↑** y **↓** para moverte por el menú, **Enter** para seleccionar y **Esc** para volver o salir desde el menú principal. Para probar una ruta, elige **Calcular ruta mínima** y selecciona **Guadalajara Centro** y **Chapala Plaza Central**. La red inicial da un trayecto de **50 minutos** por **Tonalá Plaza Central** (18 + 32 minutos).

## Cómo funciona

Cada estación es un vértice del grafo y cada conexión es una arista ponderada. `GrafoMetro` guarda los vecinos y los tiempos en una lista de adyacencia. Dijkstra usa una cola de prioridad (`std::priority_queue`) para procesar primero las estaciones con menor tiempo acumulado. Guarda el paso anterior de cada estación para reconstruir la ruta al llegar al destino.

La interfaz usa `<conio.h>` para leer las flechas y `<windows.h>` para configurar la consola de Windows. Las animaciones se hacen con texto, colores ANSI y pausas de `std::this_thread::sleep_for`.

## Pruebas

```powershell
powershell -ExecutionPolicy Bypass -File .\run_tests.ps1
```

El script compila el programa y ejecuta siete casos de consola. Genera los archivos `_entrada.txt` y `_salida.txt` en `test_outputs/`. Puedes consultar la explicación de las clases, el grafo y Dijkstra en el [reporte técnico](docs/REPORTE.md).

## Datos del curso

| | |
| --- | --- |
| Autor | Im_JVallejo |
| Centro universitario | Centro Universitario de Ciencias Exactas e Ingenierías (CUCEI) |
| Materia | Estructuras de Datos |
| Profesor | Noé Ortega Sánchez |
| Semestre | 5.º |
| Ciclo escolar | 2026-A |
