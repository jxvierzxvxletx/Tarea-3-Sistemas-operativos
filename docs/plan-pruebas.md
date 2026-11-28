# Plan y registro de pruebas

Las pruebas de ejecución están pendientes: `Archivo.cpp`, `Disco.cpp`, `Asignador.cpp`, `AsignacionContigua.cpp`, `Simulador.cpp` y `main.cpp` aún están vacíos. Ejecutarlas después de integrar esas implementaciones y registrar el resultado observado, la fecha y la versión probada. Los tiempos de término son variables por la selección aleatoria de tamaños y archivos.

| Prueba | Configuración o acción | Resultado esperado | Resultado observado |
|---|---|---|---|
| Compilación | En UNIX, ejecutar `make` | Compila y enlaza sin advertencias con `-Wall -Wextra -std=c++17`. | Pendiente |
| Contigua | 1 MB, bloques de 4 KB, contigua, archivos de 10 a 100 KB | Se asignan bloques consecutivos; al terminar se informa el motivo, archivo, bloques necesarios, libres y mayor hueco, además de estadísticas. | Pendiente |
| Enlazada | 1 MB, bloques de 4 KB, enlazada, archivos de 100 a 100 KB | Cada archivo ocupa 26 bloques de datos con 4092 bytes útiles por bloque. | Pendiente |
| Indexada | 1 MB, bloques de 4 KB, indexada, archivos de 100 a 100 KB | Cada archivo ocupa 25 bloques de datos y un bloque índice. | Pendiente |
| Eventos | 10 MB, bloques de 4 KB, cualquier mecanismo, archivos de 8 a 64 KB | Se crean archivos cada 2 s; desde el segundo 30 se elimina un archivo, se accede a otro y se registra fragmentación cada 5 s. | Pendiente |
| Validación | Probar texto, números negativos y cero, mínimo mayor que máximo y mecanismo `xyz` | Se rechaza cada entrada inválida y se vuelve a solicitar. | Pendiente |
| Costos de acceso | Comparar los tres mecanismos y comprobar posición lógica, bloque lógico y físico | Contigua cuesta 1 acceso; enlazada cuesta bloque lógico + 1; indexada cuesta número de índices recorridos + 1. Con un solo índice, cuesta 2. | Pendiente |
| Historial | 2 MB, bloques de 4 KB, indexada, archivos de 10 a 100 KB | Se registran muestras periódicas y se muestran historial, promedio y máximo al finalizar. | Pendiente |
| Liberación | Observar el mapa antes y después de eliminar un archivo | Los bloques de datos y de índice que pertenecían al archivo quedan libres. | Pendiente |
| Sin búsquedas | 1 MB, bloques de 4 KB, cualquier mecanismo, archivos de 1024 a 1024 KB | La simulación termina antes del segundo 30 y muestra promedio de accesos sin dividir por cero. | Pendiente |
| Fragmentación | Preparar huecos separados que sumen suficientes bloques libres para un archivo contiguo, pero sin un hueco individual suficiente | La asignación falla sin ocupar bloques y el motivo distingue fragmentación externa de falta de espacio total. | Pendiente |
| Múltiples índices | En una prueba controlada, usar bloques de 1 KB y un archivo de 257 KB con asignación indexada | Se necesitan 257 bloques de datos y 2 índices; el acceso al bloque lógico 256 cuesta 3 accesos. | Pendiente |

Los módulos enlazado, indexado y monitor se compilaron por separado sin advertencias según [el registro de avance](estado-avance.md); eso no demuestra su comportamiento ni el enlace del programa completo.
