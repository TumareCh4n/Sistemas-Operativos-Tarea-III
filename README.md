# Papusimulador de Archivos

**Universidad Diego Portales**  
Escuela de Informática y Telecomunicaciones  
Sistemas Operativos — Tarea N.º 3  
Semestre 2026-2

## 1. Descripción del proyecto

El proyecto consiste en un simulador de gestión de almacenamiento secundario, desarrollado en C++17, que permite representar y comparar tres mecanismos de asignación de archivos:

- Asignación contigua.
- Asignación enlazada.
- Asignación indexada.

El programa simula la creación, eliminación y acceso a archivos dentro de un disco dividido lógicamente en bloques. Durante su ejecución se registra la utilización del almacenamiento, la fragmentación externa y el costo de acceso a los datos.

Los archivos y bloques son representaciones lógicas almacenadas en memoria, por lo que no se crean archivos físicos durante la simulación.

## 2. Requisitos

- Sistema operativo UNIX/Linux.
- Compilador g++ compatible con C++17.
- Terminal de comandos.
- Bibliotecas estándar de C++.

El desarrollo y las pruebas fueron realizados en Ubuntu mediante Windows Subsystem for Linux (WSL).

No se requieren bibliotecas externas.

## 3. Compilación

Desde el directorio que contiene los archivos fuente, ejecutar:

```bash
g++ -Wall -Wextra -std=c++17 main.cpp -o simulador -lpthread
```

## 4. Ejecución

Una vez compilado el programa, ejecutar:

```bash
./simulador
```

El programa solicitará los siguientes parámetros:

| Parámetro | Unidad o valores |
|---|---|
| Tamaño del disco | MB |
| Tamaño de cada bloque | KB |
| Tamaño mínimo de archivo | Bytes |
| Tamaño máximo de archivo | Bytes |
| Método de asignación | 1, 2 o 3 |

Los métodos de asignación disponibles son:

- 1: Contigua.
- 2: Enlazada.
- 3: Indexada.

### Ejemplo de ejecución

```text
===== PAPUSIMULADOR DE ARCHIVOS =====
Tamano del disco (MB): 1
Tamano de cada bloque (KB): 4
Tamano minimo de archivo (Bytes): 20000
Tamano maximo de archivo (Bytes): 40000

Seleccione su metodo de asignacion po:
1.- Contigua
2.- Enlazada
3.- Indexada
3
```

Esta configuración representa un disco de 256 bloques de 4096 bytes cada uno, utilizando asignación indexada.

El programa valida los parámetros ingresados antes de iniciar la simulación.

## 5. Estructura del código

```text
.
├── main.cpp
├── Archivos.h
├── Bloque.h
├── Disco.h
└── README.md
```

### main.cpp

Controla el funcionamiento general del simulador:

- Ingreso y validación de parámetros.
- Inicialización del disco.
- Generación periódica de archivos.
- Eliminación aleatoria de archivos.
- Acceso a posiciones lógicas aleatorias.
- Contabilización de eventos.
- Finalización y presentación de estadísticas.

### Archivos.h

Implementa la clase Archivos, encargada de representar los archivos generados durante la simulación.

Cada archivo contiene un identificador único, nombre, extensión, tamaño en bytes y los bloques que tiene asignados. Para la asignación indexada, también almacena la ubicación de su bloque índice.

Los nombres, extensiones y tamaños se generan aleatoriamente.

### Bloque.h

Implementa la clase Bloque, que representa cada unidad lógica de almacenamiento del disco.

Cada bloque contiene:

- Identificador físico.
- Estado de ocupación.
- Identificador del archivo propietario.
- Referencia al siguiente bloque para la asignación enlazada.
- Indicador de bloque índice.
- Vector de referencias para la asignación indexada.

### Disco.h

Implementa la clase Disco, responsable de administrar el almacenamiento y realizar las operaciones de asignación, eliminación, acceso y cálculo de estadísticas.

## 6. Funciones principales

| Función | Descripción |
|---|---|
| HayNespaciosJuntosDisponibles() | Busca una secuencia suficiente de bloques libres consecutivos. |
| HayNespaciosSeparaosDisponibles() | Comprueba la disponibilidad total de bloques libres. |
| AsignacionContigua() | Asigna bloques consecutivos a un archivo. |
| AsignacionEnlazada() | Asigna bloques libres y establece enlaces entre ellos. |
| asignacionIndexada() | Reserva un bloque índice y los bloques de datos correspondientes. |
| PiteaArchivos() | Elimina un archivo del disco y libera sus bloques. |
| AccesoContiguo() | Localiza un bloque mediante su posición relativa al bloque inicial. |
| AccesoEnlazado() | Recorre los enlaces hasta encontrar el bloque solicitado. |
| AccesoIndexado() | Consulta el bloque índice para localizar el bloque de datos. |
| CantidadBloquesLibres() | Contabiliza los bloques disponibles. |
| MayorEspacioContiguo() | Determina la mayor secuencia de bloques libres consecutivos. |
| FragmentacionExterna() | Calcula el porcentaje de fragmentación externa. |
| UtilizacionDisco() | Calcula el porcentaje de bloques ocupados. |
| PrintEstadisticasDisco() | Muestra las estadísticas del almacenamiento. |

## 7. Mecanismos de asignación

### 7.1. Asignación contigua

Los archivos se almacenan en bloques físicamente consecutivos.

La cantidad de bloques necesarios se obtiene redondeando hacia arriba la división entre el tamaño del archivo y el tamaño del bloque.

El programa utiliza una estrategia First Fit, seleccionando el primer espacio contiguo suficientemente grande.

La ubicación física se obtiene sumando el número de bloque lógico al bloque inicial del archivo.

El costo de acceso es de un bloque.

Su principal desventaja es que la fragmentación externa puede impedir nuevas asignaciones, incluso cuando existe suficiente espacio libre total.

### 7.2. Asignación enlazada

Los archivos pueden almacenarse en bloques físicamente separados. Cada bloque contiene una referencia al siguiente, formando una cadena.

Se consideran 4 bytes de almacenamiento para el puntero de cada bloque.

```text
Espacio útil = Tamaño del bloque - 4 bytes
```

Para acceder a una posición lógica, se recorre la cadena desde el primer bloque hasta alcanzar el bloque correspondiente.

```text
Cantidad de accesos = Número de bloque lógico + 1
```

Este mecanismo permite aprovechar espacios libres no consecutivos, aunque aumenta el costo de acceso a posiciones alejadas del comienzo del archivo.

### 7.3. Asignación indexada

Cada archivo dispone de un bloque índice que contiene las referencias a sus bloques de datos.

Se considera un tamaño de 4 bytes por referencia.

```text
Capacidad del índice = Tamaño del bloque / 4
Bloques necesarios = Bloques de datos + 1 bloque índice
```

Para acceder a una posición lógica, primero se consulta el bloque índice y posteriormente el bloque de datos correspondiente.

El costo de acceso es de dos bloques.

La implementación utiliza un único bloque índice por archivo. Por este motivo, se valida que el tamaño máximo de archivo ingresado no supere la capacidad de dicho índice.

## 8. Funcionamiento temporal

La simulación utiliza las bibliotecas chrono y thread para gestionar los eventos periódicos.

| Evento | Primera ejecución | Frecuencia |
|---|---|---|
| Creación de archivos | Segundo 2 | Cada 2 segundos |
| Eliminación de archivos | Segundo 30 | Cada 5 segundos |
| Acceso a archivos | Segundo 30 | Cada 5 segundos |

Se utiliza un único hilo de ejecución, evitando modificaciones simultáneas sobre las estructuras de datos.

Mediante steady_clock y sleep_until se controla el instante de ejecución de cada evento, evitando ciclos de espera activa.

Cuando coinciden varios eventos en un mismo instante, se establece el siguiente orden:

1. Eliminación de archivos.
2. Acceso lógico.
3. Creación de archivos.

## 9. Fragmentación externa y estadísticas

La fragmentación externa se calcula utilizando la cantidad total de bloques libres y el tamaño del mayor espacio libre consecutivo.

```text
Fragmentación externa (%) =
(1 - Mayor espacio contiguo / Bloques libres) * 100
```

Un porcentaje de 0% indica que todo el espacio libre se encuentra agrupado en una sola región, o que no existen bloques libres.

Aunque esta métrica se registra para los tres mecanismos, únicamente la asignación contigua requiere que los espacios disponibles sean consecutivos.

La utilización del disco se calcula mediante:

```text
Utilización (%) =
(Bloques ocupados / Bloques totales) * 100
```

Al finalizar la simulación se presentan las siguientes estadísticas:

- Archivos creados, eliminados y restantes.
- Cantidad de consultas realizadas.
- Cantidad total de accesos al disco.
- Promedio de accesos por consulta.
- Fragmentación externa máxima y final.
- Bloques libres y ocupados.
- Mayor espacio contiguo disponible.
- Porcentaje de utilización del disco.

## 10. Condiciones de término

La simulación finaliza automáticamente cuando no es posible asignar un nuevo archivo debido a alguna de las siguientes condiciones:

- Cantidad insuficiente de bloques libres.
- Fragmentación externa que impide encontrar un espacio suficientemente grande en la asignación contigua.

El disco no necesita estar completamente ocupado para que finalice la simulación.

## 11. Resultados de las pruebas

Se realizaron ejecuciones completas utilizando un disco de 1 MB, bloques de 4 KB y archivos de tamaños aleatorios entre 20.000 y 40.000 bytes.

| Estadística | Contigua | Enlazada | Indexada |
|---|---:|---:|---:|
| Duración (s) | 88 | 94 | 74 |
| Archivos creados | 43 | 46 | 36 |
| Archivos eliminados | 12 | 13 | 9 |
| Archivos restantes | 31 | 33 | 27 |
| Consultas realizadas | 12 | 13 | 9 |
| Accesos totales | 12 | 51 | 18 |
| Promedio de accesos | 1 | 3,92 | 2 |
| Fragmentación máxima | 72,73% | 41,18% | 33,33% |
| Fragmentación final | 72,73% | 0% | 0% |
| Utilización final | 95,70% | 98,44% | 99,22% |
| Bloques libres finales | 11 | 4 | 2 |

En la asignación contigua se comprobó una finalización por fragmentación externa: el archivo solicitado necesitaba siete bloques consecutivos, mientras que el disco disponía de once bloques libres, pero solamente tres consecutivos.

En la asignación enlazada se verificó el acceso a archivos almacenados en bloques físicamente separados.

En la asignación indexada se comprobó la reutilización de bloques índice y el costo constante de dos accesos por consulta.

Debido a la naturaleza aleatoria de la simulación, los resultados pueden variar entre ejecuciones. Estas pruebas buscan verificar el funcionamiento de los mecanismos, no establecer una comparación experimental controlada de rendimiento.

## 12. Decisiones de diseño

- Programación orientada a objetos para separar las responsabilidades de archivos, bloques y disco.
- Utilización de vectores para representar las estructuras de almacenamiento.
- Identificadores únicos para distinguir archivos, incluso cuando sus nombres coinciden.
- Punteros y referencias de 4 bytes dentro del modelo simulado.
- Un único bloque índice por archivo.
- Accesos simulados sin mecanismos de caché.
- Numeración de bloques y posiciones lógicas desde cero.
- Conversión de unidades utilizando 1024 bytes por KB y 1024 KB por MB.
- Descarte del espacio residual que no alcanza para formar un bloque completo.
- Uso de un único hilo de ejecución para mantener la consistencia de las estructuras.
- Generación pseudoaleatoria mediante rand(), inicializada con el tiempo del sistema.

## 13. Conclusión

El simulador permite observar las principales diferencias entre los mecanismos de asignación de archivos estudiados en la asignatura, considerando la utilización del almacenamiento, el costo de acceso y los efectos de la fragmentación externa.

Las pruebas realizadas permitieron verificar la creación, eliminación, reutilización de bloques, acceso lógico y finalización automática de la simulación para los tres mecanismos implementados.