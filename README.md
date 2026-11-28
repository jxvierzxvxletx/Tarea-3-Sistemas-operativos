# Simulador de asignación de archivos en disco

Tarea 3 de Sistemas Operativos, Universidad Diego Portales, 2026-2.

- Integrantes: Javier Zavaleta y Martina Veloso.
- Video de demostración: se agregará al finalizar el proyecto (máximo 12 minutos).

**Estado:** el proyecto está en desarrollo. Los módulos de asignación enlazada, indexada y monitor están implementados; la base del disco, el ciclo de simulación y el programa principal aún están pendientes. Por ello, las instrucciones de ejecución describen el programa previsto y todavía no se puede ejecutar el simulador completo.

## Requisitos, compilación y ejecución

Se necesita un ambiente UNIX, `make` y un compilador compatible con C++17. Una vez integrados todos los módulos:

```bash
make
./simulador
```

El `Makefile` compila con `g++ -Wall -Wextra -std=c++17 -Iinclude` y enlaza con `-lpthread`. Para borrar los objetos generados y el ejecutable se puede usar `make clean`.

## Parámetros

El programa solicitará los siguientes valores por consola:

| Parámetro | Valores admitidos |
|---|---|
| Tamaño del disco | Entero entre 1 y 1024 MB. |
| Tamaño de bloque | Entero de al menos 1 KB y no mayor que el disco. |
| Mecanismo | `contigua`, `enlazada` o `indexada`. |
| Tamaño mínimo de archivo | Entero de al menos 1 KB. |
| Tamaño máximo de archivo | Entero mayor o igual al mínimo y no mayor que el disco. |

Las entradas inválidas deberán rechazarse y solicitarse nuevamente. Un ejemplo es un disco de 1 MB, bloques de 4 KB y archivos entre 10 y 100 KB; la duración varía por la elección aleatoria de tamaños.

## Funcionamiento previsto

El disco se representa como una secuencia de bloques libres u ocupados. Los archivos son simulados y no se crean como archivos reales. Cada dos segundos se intenta crear uno de tamaño aleatorio dentro del rango indicado. Desde el segundo 30, cada cinco segundos se elimina un archivo aleatorio, se simula el acceso a una posición lógica y se registra la fragmentación externa. Si coinciden eventos, primero se crea, luego se elimina y finalmente se accede.

La simulación termina cuando no se puede asignar un archivo. El informe final debe incluir el motivo con los bloques necesarios, libres y el mayor hueco; también la utilización, archivos creados y eliminados, fragmentación y promedio de accesos. El mapa usa `.` para bloques libres y letras para los ocupados; si hay más de 2048 bloques se muestra un aviso.

## Mecanismos y decisiones de diseño

- **Contigua:** primer hueco libre suficiente, con bloques consecutivos. Un acceso cuesta 1; puede fallar por falta de un hueco continuo aunque haya suficientes bloques libres en total.
- **Enlazada:** usa los primeros bloques libres, que pueden estar dispersos. Cada bloque reserva 4 bytes para el puntero; localizar el bloque lógico `L` cuesta `L + 1` accesos.
- **Indexada:** reserva bloques índice y después bloques de datos. Cada puntero ocupa 4 bytes; si se necesitan varios índices, se consideran enlazados. El costo es la cantidad de índices recorridos más un acceso al bloque de datos.

La fragmentación externa se calcula como `(1 - mayor hueco libre / bloques libres) × 100`; si no quedan bloques libres, vale 0. Se guarda una muestra por evento periódico. La asignación debe ser atómica: si el archivo no cabe, no se ocupa ningún bloque. Los cálculos de bloques usan redondeo hacia arriba con enteros.

## Archivos del proyecto

Las declaraciones están en `include/` y las implementaciones en `src/`. La siguiente tabla distingue los módulos disponibles de los que aún faltan implementar.

| Archivo o módulo | Función | Estado |
|---|---|---|
| `Constantes.h` | Define el valor de bloque libre, el tamaño del puntero y los intervalos de la simulación. | Disponible |
| `AsignacionEnlazada` | Calcula bloques y costo de acceso, y asigna los primeros bloques libres. | Implementado |
| `AsignacionIndexada` | Calcula y asigna bloques índice y de datos, y el costo de acceso. | Implementado |
| `Monitor` | Registra búsquedas y fragmentación, muestra el estado y las estadísticas finales. | Implementado |
| `Archivo`, `Disco` y `Asignador` | Representarán archivos y bloques y permitirán liberar bloques. | Declaraciones disponibles; implementaciones pendientes |
| `AsignacionContigua` | Administrará la asignación en bloques consecutivos. | Declaración disponible; implementación pendiente |
| `Simulador` y `main.cpp` | Coordinarán los eventos, la entrada de parámetros y el inicio del programa. | Implementaciones pendientes |
| `Makefile` | Contiene las reglas de compilación y limpieza. | Disponible; enlace completo pendiente |
| `docs/plan-pruebas.md` | Describe las pruebas y sus resultados pendientes. | Disponible |

## Verificación

El [plan de pruebas](docs/plan-pruebas.md) cubre los tres mecanismos, entradas inválidas, eventos, costos, fragmentación y estadísticas. Sus pruebas integradas están pendientes hasta completar la base del programa.
