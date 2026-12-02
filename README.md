# Simulador de asignación de archivos en disco

Tarea 3 de Sistemas Operativos, Universidad Diego Portales, 2026-2.

Integrantes: Javier Zavaleta y Martina Veloso.

Video de demostración: pendiente de incorporar el enlace.

## Requisitos, compilación y ejecución

Se requiere un ambiente UNIX, `make` y un compilador compatible con C++17. Para compilar y ejecutar el programa:

```bash
make
./simulador
```

El `Makefile` utiliza `g++ -Wall -Wextra -std=c++17 -Iinclude` y enlaza con `-lpthread`. Para eliminar los archivos compilados y el ejecutable se puede utilizar `make clean`.

## Parámetros

El programa solicita por consola los siguientes valores:

| Parámetro | Valores admitidos |
|---|---|
| Tamaño del disco | Entero entre 1 y 1024 MB. |
| Tamaño de bloque | Entero entre 1 KB y el tamaño del disco en KB. |
| Mecanismo | `1` para contigua, `2` para enlazada o `3` para indexada. |
| Tamaño mínimo de archivo | Entero entre 1 KB y el tamaño del disco en KB. |
| Tamaño máximo de archivo | Entero entre el mínimo indicado y el tamaño del disco en KB. |

Las entradas inválidas se rechazan y se solicitan nuevamente. Por ejemplo, se puede utilizar un disco de 1 MB, bloques de 4 KB y archivos de entre 10 y 100 KB. La duración depende de los tamaños generados aleatoriamente.

## Funcionamiento

El disco se representa como una secuencia de bloques libres u ocupados. Los archivos son simulados y no se crean como archivos físicos. Cada dos segundos se intenta crear un archivo de tamaño aleatorio dentro del rango indicado. Desde el segundo 30, cada cinco segundos se elimina un archivo aleatorio, se simula el acceso a una posición lógica y se registra la fragmentación externa. Si los eventos coinciden, se crea el archivo antes de la eliminación y el acceso.

La simulación termina cuando no se puede asignar un archivo. Se informa el motivo, el archivo que no cupo, los bloques necesarios, los bloques libres y el mayor hueco libre. Las estadísticas finales incluyen utilización, archivos creados y eliminados, fragmentación y promedio de accesos.

El mapa representa los bloques libres con `.` y los ocupados con letras asociadas al identificador del archivo, con 64 caracteres por línea. Si el disco tiene más de 2048 bloques, se muestra un aviso en lugar del mapa.

## Mecanismos y decisiones de diseño

- **Contigua:** selecciona el primer hueco libre suficiente y asigna bloques consecutivos. El acceso cuesta una operación. La asignación puede fallar por fragmentación externa aunque existan suficientes bloques libres en total.
- **Enlazada:** utiliza los primeros bloques libres, que pueden estar dispersos. Cada bloque reserva 4 bytes para un puntero. Localizar el bloque lógico `L` cuesta `L + 1` accesos.
- **Indexada:** reserva primero bloques índice y luego bloques de datos. Cada puntero ocupa 4 bytes. Si se requieren varios bloques índice, se consideran enlazados; el costo es la cantidad de índices recorridos más un acceso al bloque de datos.

La fragmentación externa se calcula como `(1 - mayor hueco libre / bloques libres) × 100`; si no quedan bloques libres, su valor es cero. Se registra una muestra por evento periódico. Si un archivo no cabe, la asignación no ocupa bloques. Los cálculos de bloques utilizan redondeo hacia arriba con aritmética entera.

## Organización del proyecto

Las declaraciones se encuentran en `include/` y las implementaciones en `src/`:

| Módulo | Función |
|---|---|
| `Archivo` | Almacena los datos del archivo y sus bloques asignados. |
| `Disco` | Representa los bloques y calcula utilización y fragmentación. |
| `Asignador` | Define la interfaz común y libera los bloques de un archivo. |
| `AsignacionContigua`, `AsignacionEnlazada` y `AsignacionIndexada` | Implementan los mecanismos de asignación y búsqueda. |
| `Monitor` | Registra accesos y fragmentación, y presenta las estadísticas. |
| `Simulador` | Coordina la creación, eliminación y los eventos periódicos. |
| `main.cpp` | Solicita los parámetros e inicia la simulación. |

## Verificación

El programa completo se compiló y enlazó sin advertencias con las opciones estrictas indicadas. El [plan de pruebas](docs/plan-pruebas.md) describe los casos de integración; sus resultados siguen pendientes de ejecución y registro.
