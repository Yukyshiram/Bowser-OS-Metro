# Reporte técnico de Bowser OS - Metro Nexus Jalisco

## Datos del proyecto

**Materia:** Estructuras de Datos  
**Profesor:** Noé Ortega Sánchez  
**Semestre:** 5.º  
**Ciclo escolar:** 2026-A  
**Tema:** Grafos ponderados y recorrido minimo  
**Lenguaje:** C++  
**Tipo de aplicacion:** Programa de consola interactivo  
**Nombre del sistema:** Bowser OS - Metro Nexus Jalisco  

> Este archivo esta documentado para servir como fuente principal del reporte final. Puede copiarse a Microsoft Word, completarse con capturas de pantalla y exportarse como PDF.

---

## 1. Introduccion al problema

El proyecto consiste en desarrollar un sistema basado en grafos que permita representar una red de estaciones conectadas entre si. El objetivo principal es modelar una estructura donde cada estacion funcione como un vertice y cada conexion entre estaciones funcione como una arista ponderada.

La problematica que se busca resolver es encontrar rutas eficientes dentro de una red de transporte ficticia llamada **Metro Nexus Jalisco**, integrada dentro de una interfaz de consola llamada **Bowser OS**. En este sistema, el usuario puede consultar estaciones, revisar conexiones, agregar nuevos puntos, eliminar elementos y calcular la ruta minima entre dos estaciones.

Este tipo de problema es comun en sistemas reales como mapas, rutas de transporte, redes logisticas, videojuegos, aplicaciones de navegacion y sistemas de distribucion. Por esa razon, el uso de grafos resulta adecuado, ya que permite representar relaciones entre puntos y calcular caminos optimos con base en un peso.

En este proyecto, los pesos de las aristas representan **tiempos aproximados de traslado en minutos** entre estaciones. Para resolver el recorrido minimo se utilizo el algoritmo de **Dijkstra**, debido a que permite encontrar la ruta de menor costo desde una estacion origen hasta una estacion destino en grafos con pesos positivos.

---

## 2. Objetivos

### 2.1 Objetivo general

Desarrollar un programa en C++ que represente una red mediante un grafo ponderado, permita administrar vertices y aristas, y calcule recorridos minimos utilizando el algoritmo de Dijkstra.

### 2.2 Objetivos especificos

- Representar estaciones mediante una clase.
- Implementar un grafo ponderado mediante listas de adyacencia.
- Permitir insertar y eliminar vertices.
- Permitir insertar y eliminar aristas ponderadas.
- Mostrar el listado de vertices y aristas del grafo.
- Calcular la ruta minima entre dos estaciones usando Dijkstra.
- Mostrar la ruta completa, los vertices visitados y el peso total.
- Crear una interfaz de consola clara e interactiva.
- Generar evidencia de funcionamiento mediante pruebas automatizadas.

---

## 3. Explicacion de la implementacion realizada

El proyecto fue desarrollado en C++ utilizando programacion orientada a objetos. La aplicacion funciona en consola y cuenta con un menu interactivo controlado con las flechas del teclado. Tambien incluye animaciones de inicio, transiciones visuales y una estructura modular para separar la logica del grafo, la interfaz y las pruebas.

La version principal del proyecto se encuentra en la carpeta `src`.

```text
src/
  main.cpp
  app/
    BowserOSApp.h
    BowserOSApp.cpp
    ModoPrueba.h
    ModoPrueba.cpp
  core/
    Estacion.h
    Estacion.cpp
    GrafoMetro.h
    GrafoMetro.cpp
    RutaResultado.h
  ui/
    Animaciones.h
    Animaciones.cpp
    Colores.h
    ConsolaUtils.h
    ConsolaUtils.cpp
    MenuInteractivo.h
    MenuInteractivo.cpp
```

### 3.1 Funcion de cada modulo

**`main.cpp`**  
Es el punto de entrada del programa. Si el usuario ejecuta el programa normalmente, inicia la aplicacion visual de consola. Si recibe parametros de prueba, ejecuta el modo de pruebas automatizadas.

```cpp
int main(int argc, char* argv[]) {
    if (argc > 1) {
        ejecutarModoPrueba(argc, argv);
        return 0;
    }

    BowserOSApp app;
    app.ejecutar();
    return 0;
}
```

**`Estacion`**  
Representa cada vertice del grafo. Cada estacion almacena nombre, municipio, tipo y descripcion.

```cpp
class Estacion {
private:
    std::string nombreEstacion;
    std::string municipio;
    std::string tipo;
    std::string descripcion;
};
```

**`GrafoMetro`**  
Contiene la estructura principal del grafo. Utiliza una lista de adyacencia para guardar las conexiones entre estaciones. Cada conexion almacena el indice de la estacion vecina y el peso de la arista.

```cpp
std::vector<Estacion> estaciones;
std::vector<std::vector<std::pair<int, int> > > listaAdyacencia;
```

**`RutaResultado`**  
Guarda el resultado de Dijkstra: si la ruta fue encontrada, el peso total, la ruta completa, los vertices visitados, el detalle de tramos y un mensaje de estado.

```cpp
struct RutaResultado {
    bool encontrada;
    int pesoTotal;
    std::vector<std::string> ruta;
    std::vector<std::string> visitados;
    std::vector<std::string> detalleTramos;
    std::string mensaje;
};
```

**`BowserOSApp`**  
Administra el menu principal, la interaccion con el usuario y las operaciones disponibles, como crear estaciones, crear conexiones, eliminar elementos y calcular rutas minimas.

**`ui/`**  
Contiene funciones relacionadas con la presentacion en consola: colores, limpieza de pantalla, animaciones, pausas, menus interactivos y transiciones.

**`ModoPrueba`**  
Permite ejecutar pruebas desde consola sin usar el menu interactivo. Esto ayuda a generar evidencia en archivos `.txt`.

---

## 4. Compilacion y ejecucion

Para compilar el proyecto se utiliza el siguiente comando:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/core/Estacion.cpp src/core/GrafoMetro.cpp src/ui/ConsolaUtils.cpp src/ui/Animaciones.cpp src/ui/MenuInteractivo.cpp src/app/BowserOSApp.cpp src/app/ModoPrueba.cpp -o BowserOS.exe
```

Para ejecutar el programa:

```powershell
.\BowserOS.exe
```

Para ejecutar las pruebas automatizadas:

```powershell
powershell -ExecutionPolicy Bypass -File .\run_tests.ps1
```

---

## 5. Funcionamiento del sistema

Al iniciar el sistema se muestra una animacion de carga de **Bowser OS**. Despues aparece el menu principal, desde el cual el usuario puede seleccionar opciones usando las flechas del teclado.

El sistema fue disenado para que el usuario no tenga que escribir manualmente los nombres de las estaciones al seleccionar origen, destino o conexiones. En su lugar, se muestran listas interactivas para evitar errores de escritura y hacer mas claro el funcionamiento durante una exposicion.

### 5.1 Opciones principales

- Ver estaciones registradas.
- Ver conexiones activas.
- Ver conexiones de una estacion.
- Conectar estacion aislada.
- Modo demo guiado.
- Ver mapa detallado.
- Crear estacion.
- Crear conexion.
- Eliminar estacion.
- Eliminar conexion.
- Calcular ruta minima.
- Modo demostracion de Dijkstra.
- Salir del sistema.

### 5.2 Descripcion de las opciones

**Ver estaciones registradas:** muestra todas las estaciones disponibles con su municipio, tipo y descripcion. Sirve para comprobar los vertices cargados en el grafo.

**Ver conexiones activas:** muestra las aristas existentes entre estaciones, junto con su peso en minutos. Sirve para comprobar que el grafo esta ponderado.

**Ver conexiones de una estacion:** permite seleccionar una estacion y consultar unicamente sus conexiones directas. Esto ayuda a entender la lista de adyacencia.

**Conectar estacion aislada:** permite seleccionar una estacion sin conexiones y enlazarla con otra estacion existente. Esto evita que una estacion quede fuera de las rutas calculadas por Dijkstra.

**Modo demo guiado:** ejecuta una ruta de ejemplo predefinida para mostrar rapidamente el funcionamiento del recorrido minimo.

**Ver mapa detallado:** imprime el grafo en formato de lista de adyacencia, mostrando cada estacion y sus vecinos.

**Crear estacion:** inserta un nuevo vertice en el grafo, solicitando nombre, municipio, tipo y descripcion.

**Crear conexion:** inserta una nueva arista ponderada entre dos estaciones, solicitando el tiempo estimado en minutos.

**Eliminar estacion:** elimina un vertice y tambien elimina sus conexiones asociadas.

**Eliminar conexion:** elimina una arista entre dos estaciones sin borrar las estaciones.

**Calcular ruta minima:** solicita estacion origen y destino, ejecuta Dijkstra y muestra la ruta completa, el detalle por tramo y el peso total.

**Modo demostracion de Dijkstra:** ejecuta Dijkstra mostrando una animacion de los vertices visitados antes de presentar el resultado.

---

## 6. Grafo desarrollado

El grafo representa una red ficticia de transporte llamada **Metro Nexus Jalisco**. Cada estacion es un vertice y cada conexion entre estaciones es una arista ponderada. El peso indica el tiempo aproximado de traslado en minutos.

### 6.1 Estaciones precargadas

El sistema carga automaticamente estaciones inspiradas en municipios y zonas importantes de Jalisco:

- Guadalajara Centro.
- Zapopan Plaza Central.
- Tlaquepaque Plaza Central.
- Tonala Plaza Central.
- Tlajomulco Plaza Central.
- Chapala Plaza Central.
- El Salto Plaza Central.
- Juanacatlan Plaza Central.
- Ixtlahuacan Plaza Central.
- Tala Plaza Central.
- Tequila Plaza Central.
- Puerto Vallarta Plaza Central.

### 6.2 Conexiones iniciales del grafo

Algunas conexiones iniciales son:

```text
Guadalajara Centro <-> Zapopan Plaza Central (12 min)
Guadalajara Centro <-> Tlaquepaque Plaza Central (10 min)
Guadalajara Centro <-> Tonala Plaza Central (18 min)
Guadalajara Centro <-> Tlajomulco Plaza Central (25 min)
Guadalajara Centro <-> El Salto Plaza Central (22 min)
Guadalajara Centro <-> Puerto Vallarta Plaza Central (180 min)
Zapopan Plaza Central <-> Tala Plaza Central (28 min)
Zapopan Plaza Central <-> Tequila Plaza Central (55 min)
Tlaquepaque Plaza Central <-> El Salto Plaza Central (12 min)
Tonala Plaza Central <-> Chapala Plaza Central (32 min)
Tlajomulco Plaza Central <-> Chapala Plaza Central (30 min)
Tequila Plaza Central <-> Puerto Vallarta Plaza Central (140 min)
```

### 6.3 Representacion mediante lista de adyacencia

El grafo se implemento con una lista de adyacencia, porque permite guardar de manera eficiente las conexiones de cada vertice. Cada estacion tiene una lista de estaciones vecinas junto con el peso de la conexion.

Ejemplo conceptual:

```text
Guadalajara Centro:
  -> Zapopan Plaza Central (12)
  -> Tlaquepaque Plaza Central (10)
  -> Tonala Plaza Central (18)
  -> Tlajomulco Plaza Central (25)

Tonala Plaza Central:
  -> Guadalajara Centro (18)
  -> Tlaquepaque Plaza Central (15)
  -> Chapala Plaza Central (32)
  -> Juanacatlan Plaza Central (14)
```

Esta representacion facilita recorrer rapidamente las conexiones de una estacion y es adecuada para aplicar Dijkstra.

### 6.4 Relacion con los requisitos del proyecto

| Requisito | Cumplimiento en el proyecto |
| --- | --- |
| Grafo con al menos 8 vertices | Se cargan 12 estaciones iniciales |
| Vertices representados con una clase | Cada estacion se representa con la clase `Estacion` |
| Aristas ponderadas | Cada conexion tiene un peso en minutos |
| Insertar vertice | Opcion "Crear estacion" |
| Insertar arista | Opcion "Crear conexion" |
| Eliminar vertice | Opcion "Eliminar estacion" |
| Eliminar arista | Opcion "Eliminar conexion" |
| Imprimir vertices/aristas | Opciones "Ver estaciones", "Ver conexiones" y "Ver mapa detallado" |
| Recorrido minimo | Dijkstra entre estacion origen y destino |
| Mostrar vértices recorridos | La ruta muestra las estaciones por las que se pasa. El modo demostración anima el orden de visita de Dijkstra. |
| Mostrar peso total | El resultado muestra el tiempo total en minutos |

---

## 7. Recorrido minimo utilizado: Dijkstra

Para calcular el recorrido minimo se utilizo el algoritmo de **Dijkstra**. Este algoritmo encuentra el camino de menor peso desde un vertice origen hacia los demas vertices del grafo, siempre que los pesos sean positivos.

En este proyecto, Dijkstra se utiliza para encontrar la ruta mas rapida entre dos estaciones, donde el peso representa minutos de traslado.

### 7.1 Razon de eleccion

Se eligio Dijkstra porque:

- Trabaja correctamente con grafos ponderados.
- Permite encontrar rutas minimas desde un origen.
- Es adecuado cuando los pesos no son negativos.
- Es facil de explicar y defender en una exposicion de estructuras de datos.
- Se adapta al problema de rutas entre estaciones.

### 7.2 Implementacion general

La funcion principal se encuentra en `GrafoMetro.cpp` y se llama:

```cpp
RutaResultado GrafoMetro::calcularRutaMinima(const std::string& origen,
                                             const std::string& destino) const
```

La implementacion utiliza:

- Un vector `distancia` para guardar la mejor distancia conocida hacia cada estacion.
- Un vector `previo` para reconstruir la ruta final.
- Un vector `visitado` para evitar procesar dos veces una estacion.
- Una cola de prioridad para seleccionar primero la estacion con menor distancia acumulada.

Fragmento representativo:

```cpp
std::vector<int> distancia(estaciones.size(), INFINITO);
std::vector<int> previo(estaciones.size(), -1);
std::vector<bool> visitado(estaciones.size(), false);
std::priority_queue<NodoDistancia,
                    std::vector<NodoDistancia>,
                    std::greater<NodoDistancia> > cola;

distancia[inicio] = 0;
cola.push(std::make_pair(0, inicio));
```

El algoritmo revisa las estaciones vecinas y actualiza la distancia si encuentra un camino mas corto:

```cpp
if (!visitado[vecino] && distanciaActual + peso < distancia[vecino]) {
    distancia[vecino] = distanciaActual + peso;
    previo[vecino] = actual;
    cola.push(std::make_pair(distancia[vecino], vecino));
}
```

Finalmente, se reconstruye la ruta desde el destino hacia el origen usando el vector `previo`, y se muestra con los nombres reales de las estaciones, no con indices internos.

### 7.3 Explicacion paso a paso

1. El usuario selecciona una estacion origen y una estacion destino.
2. El programa busca los indices internos de esas estaciones.
3. Se inicializan todas las distancias como infinito.
4. La distancia de la estacion origen se coloca en cero.
5. Se usa una cola de prioridad para procesar primero la estacion con menor distancia acumulada.
6. Por cada estacion procesada, se revisan sus vecinos directos.
7. Si se encuentra una ruta mas corta hacia un vecino, se actualiza su distancia y se guarda el vertice previo.
8. Cuando se llega al destino, se reconstruye la ruta usando el vector `previo`.
9. El menú muestra la ruta con los nombres de las estaciones, el detalle por tramo y el peso total. El modo demostración anima las visitas del algoritmo y el modo de pruebas las imprime por nombre.

---

## 8. Ejemplo de ejecucion

Un ejemplo de ruta minima calculada por el sistema es:

```text
Origen: Guadalajara Centro
Destino: Chapala Plaza Central

Ruta minima:
Guadalajara Centro
Tonala Plaza Central
Chapala Plaza Central

Peso total: 50 minutos

Detalle por tramo:
Guadalajara Centro -> Tonala Plaza Central (18 min)
Tonala Plaza Central -> Chapala Plaza Central (32 min)

Vertices visitados:
Guadalajara Centro
Tlaquepaque Plaza Central
Zapopan Plaza Central
Tonala Plaza Central
El Salto Plaza Central
Tlajomulco Plaza Central
Juanacatlan Plaza Central
Ixtlahuacan Plaza Central
Tala Plaza Central
Chapala Plaza Central
```

En este caso, el algoritmo encontro que la ruta mas corta de Guadalajara Centro a Chapala Plaza Central es pasar por Tonala Plaza Central, con un tiempo total de 50 minutos.

---

## 9. Capturas sugeridas para el reporte en Word

Al pasar este contenido a Word, se recomienda insertar capturas de pantalla en esta seccion. Cada captura debe tener un pie de figura breve.

| Numero | Captura | Que debe mostrar | Razon de incluirla |
| --- | --- | --- | --- |
| 1 | Inicio de Bowser OS | Logo/animacion y carga inicial | Evidencia de interfaz y presentacion |
| 2 | Menu principal | Opciones del sistema | Muestra la navegacion del programa |
| 3 | Estaciones registradas | Lista de vertices | Comprueba los vertices del grafo |
| 4 | Conexiones activas | Aristas con pesos | Comprueba el grafo ponderado |
| 5 | Mapa detallado | Lista de adyacencia | Explica como se representa el grafo |
| 6 | Crear estacion | Captura de datos de una nueva estacion | Evidencia de insertar vertice |
| 7 | Crear conexion | Seleccion de estaciones y peso | Evidencia de insertar arista |
| 8 | Dijkstra | Ruta, visitados y peso total | Evidencia del recorrido minimo |
| 9 | Pruebas | Script ejecutado correctamente | Evidencia de validacion |

Formato recomendado para Word:

```text
[INSERTAR CAPTURA: Menu principal de Bowser OS]
Figura 1. Menu principal del sistema, donde se observan las opciones disponibles.
```

---

## 10. Pruebas realizadas

El proyecto incluye un script llamado `run_tests.ps1`, el cual compila el programa y ejecuta varios casos de prueba automaticamente. Las salidas se guardan en la carpeta `test_outputs`.

Casos incluidos:

- Listado de estaciones y conexiones.
- Impresion del mapa completo.
- Ruta minima entre Guadalajara Centro y Chapala Plaza Central.
- Consulta de conexiones de una estacion especifica.
- Validacion de estaciones aisladas.
- Ruta minima entre Zapopan Plaza Central y Puerto Vallarta Plaza Central.
- Insercion y eliminacion de una estacion de prueba.

### 10.1 Archivos de evidencia generados

| Archivo | Contenido |
| --- | --- |
| `bowser_test_01_listado_salida.txt` | Estaciones y conexiones iniciales |
| `bowser_test_02_mapa_salida.txt` | Mapa detallado del grafo |
| `bowser_test_03_dijkstra_guadalajara_chapala_salida.txt` | Ruta minima Guadalajara-Chapala |
| `bowser_test_04_conexiones_estacion_salida.txt` | Conexiones de Guadalajara Centro |
| `bowser_test_05_aisladas_salida.txt` | Validacion de estaciones aisladas |
| `bowser_test_06_dijkstra_zapopan_puerto_vallarta_salida.txt` | Ruta minima larga |
| `bowser_test_07_operaciones_salida.txt` | Insertar/eliminar estacion y conexion |

### 10.2 Resultado esperado

Al ejecutar el script de pruebas debe aparecer:

```text
Pruebas Bowser OS ejecutadas correctamente.
Archivos generados en: ...\test_outputs
```

Este mensaje indica que el proyecto compiló y que los casos se ejecutaron hasta el final. Los archivos de salida permiten revisar los resultados de cada caso.

---

## 11. Conclusion

En este proyecto se desarrollo una aplicacion de consola en C++ basada en grafos ponderados. El sistema permite representar una red de estaciones, administrar vertices y aristas, mostrar el mapa completo y calcular rutas minimas mediante el algoritmo de Dijkstra.

Durante el desarrollo se reforzaron conceptos importantes de estructuras de datos, especialmente la representacion de grafos mediante listas de adyacencia, el uso de clases, la separacion de responsabilidades en modulos y la aplicacion de algoritmos de recorrido minimo.

Tambien se resolvio el problema de encontrar la ruta mas eficiente entre dos puntos de una red, utilizando pesos que representan tiempos aproximados de traslado. Esto demuestra como una estructura de datos teorica puede aplicarse a problemas practicos como transporte, mapas, logistica o videojuegos.

El resultado es un programa de consola que permite editar el grafo y comparar los tiempos de traslado usando Dijkstra. La red inicial tiene 12 estaciones y 25 conexiones. El número de conexiones por estación varía según el tramo y los cambios que haga el usuario durante la ejecución.

---

## 12. Guia para explicar el proyecto en exposicion

Para presentar el proyecto se puede seguir este orden:

1. Explicar que el sistema representa una red de estaciones mediante un grafo.
2. Mencionar que cada estacion es un vertice y cada conexion es una arista.
3. Explicar que los pesos representan minutos de traslado.
4. Mostrar el menu principal y las opciones disponibles.
5. Mostrar el listado de estaciones para evidenciar los vertices.
6. Mostrar las conexiones para evidenciar las aristas ponderadas.
7. Ejecutar una ruta minima con Dijkstra.
8. Explicar la ruta obtenida, los vertices visitados y el peso total.
9. Mencionar que el proyecto esta modularizado por clases.
10. Cerrar explicando que Dijkstra se eligio porque trabaja con pesos positivos.

Frase corta para defender Dijkstra:

```text
Se eligio Dijkstra porque el grafo tiene pesos positivos y el objetivo es encontrar la ruta de menor costo entre una estacion origen y una estacion destino. En este caso, el costo representa minutos de traslado.
```

Frase corta para explicar la lista de adyacencia:

```text
La lista de adyacencia guarda, para cada estacion, solamente sus conexiones directas. Esto permite consultar rapidamente los vecinos de un vertice y facilita la ejecucion del algoritmo de Dijkstra.
```

Frase corta para explicar la programacion orientada a objetos:

```text
El proyecto usa programacion orientada a objetos porque separa las responsabilidades: la clase Estacion representa los vertices, GrafoMetro administra la estructura del grafo y BowserOSApp controla la interaccion con el usuario.
```

---

## 13. Instrucciones para entregar en Word y PDF

La consigna indica que el reporte final debe realizarse en Word y convertirse a PDF. Para hacerlo:

1. Copiar el contenido de este `README.md`.
2. Pegarlo en un documento de Microsoft Word.
3. Aplicar estilos de Word: Titulo 1, Titulo 2 y Titulo 3.
4. Agregar portada con nombre del alumno, materia, profesor, grupo y fecha.
5. Insertar capturas de pantalla en la seccion correspondiente.
6. Agregar pie de imagen debajo de cada captura.
7. Revisar que el codigo y ejemplos tengan formato legible.
8. Insertar numero de pagina.
9. Exportar desde Word usando: **Archivo > Exportar > Crear documento PDF/XPS**.
10. Subir el archivo PDF final del proyecto.

---

## 14. Checklist final del reporte

Antes de entregar, verificar que el documento de Word/PDF incluya:

- Portada.
- Introduccion al problema.
- Explicacion de la implementacion.
- Capturas de pantalla del programa.
- Explicacion del grafo.
- Lista o imagen del grafo desarrollado.
- Codigo representativo.
- Explicacion de Dijkstra.
- Ejemplo de ruta minima.
- Evidencia de pruebas.
- Conclusion.
- PDF exportado desde Word.

---

## 15. Archivos importantes

- `src/main.cpp`: punto de entrada del programa.
- `src/core/Estacion.h` y `src/core/Estacion.cpp`: clase que representa cada estacion.
- `src/core/GrafoMetro.h` y `src/core/GrafoMetro.cpp`: grafo, conexiones y algoritmo de Dijkstra.
- `src/core/RutaResultado.h`: estructura que almacena el resultado de una ruta minima.
- `src/app/BowserOSApp.h` y `src/app/BowserOSApp.cpp`: menu principal e interaccion con el usuario.
- `src/app/ModoPrueba.h` y `src/app/ModoPrueba.cpp`: modo de pruebas automatizadas.
- `src/ui/`: utilidades visuales de consola.
- `run_tests.ps1`: script para compilar y generar salidas de prueba.
- `test_outputs/`: carpeta donde se guardan evidencias de pruebas en texto.

---
