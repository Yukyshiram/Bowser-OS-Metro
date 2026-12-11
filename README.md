# Bowser OS - Metro Nexus Jalisco

Soy **[Im_JVallejo](https://github.com/Yukyshiram)** y hice este proyecto para **Estructuras de Datos** en CUCEI. La idea fue imaginar un metro que conectara plazas centrales de Jalisco. Lo hice en C++ y le puse **Bowser OS** al menú de consola, con su propia animación de arranque.

Puedes cambiar las estaciones y sus conexiones, elegir de dónde sales y adónde vas, y ver qué ruta toma menos tiempo.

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

## Créditos

**Autor:** Im_JVallejo · [@Yukyshiram en GitHub](https://github.com/Yukyshiram)

Si lo pruebas, empieza con Guadalajara → Chapala. Luego elimina la conexión entre Tonalá y Chapala, vuelve a calcular y fíjate por dónde te manda ahora. ¡Gracias por probar Bowser OS!

## Más información

- **Profe** · Noé Ortega Sánchez
- **Universidad** · Universidad de Guadalajara, Centro Universitario de Ciencias Exactas e Ingenierías (CUCEI)
- **Materia** · Estructuras de Datos
- **Semestre** · 5.º
- **Ciclo escolar** · 2026-A
