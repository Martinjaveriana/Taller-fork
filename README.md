# Taller 02 — Fork y Pipes
**Sistemas Operativos 2026-30 | Pontificia Universidad Javeriana**

## Descripción
Programa en C que crea 3 procesos hijos con `fork()` para calcular sumas de arreglos de enteros leídos desde dos ficheros, comunicando los resultados al padre mediante `pipe()`.

## Compilación
```bash
make
```

## Uso
```bash
./taller_procesos <archivo00> <N1> <archivo01> <N2>
```
| Parámetro | Descripción |
|-----------|-------------|
| `arch`    | Fichero con el primer arreglo de enteros |
| `N1`      | Cantidad de elementos a leer del fichero00 |
| `arch2`   | Fichero con el segundo arreglo de enteros |
| `N2`      | Cantidad de elementos a leer del fichero01 |

### Ejemplo
```bash
./taller_procesos datos00.txt 5 datos01.txt 4
```

## Formato de los ficheros de entrada
Enteros separados por espacios, terminados con un punto `.` en la última línea:
```
10 20 30 40 50
.
```

## Estructura del programa
- **Hijo 1** → suma los `N1` elementos del `archivo00`
- **Hijo 2** → suma los `N2` elementos del `archivo01`
- **Hijo 3** → suma total de ambos ficheros
- **Padre** → recibe los 3 resultados por `pipe()` y los imprime

## Autores
Martin Sanmiguel Delgado, Julián Díaz