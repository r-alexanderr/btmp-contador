# Diseño (v1)

## Objetivo
Contar los intentos de login fallidos por usuario a partir de `btmp` y mostrarlos ordenados de mayor a menor.

## Formato de entrada
`btmp` es un archivo binario formado por registros consecutivos de tamaño fijo (`struct utmp`, definida en `<utmp.h>`). Cada registro representa un intento fallido y contiene, entre otros campos, el nombre de usuario (`ut_user`), el host o IP de origen (`ut_host`) y la fecha (`ut_tv`). El programa lee los registros uno por uno hasta el final del archivo.

## Módulos
- **`conteo.c` / `conteo.h`**: tabla de conteo. Funciones:
  - `iniciarTabla`: deja la tabla vacía.
  - `buscarUsuario`: devuelve la posición de un usuario en la tabla, o indica que no existe.
  - `registrarFallo`: suma un fallo al usuario; si es nuevo, lo agrega con conteo 1.
  - `ordenarMayorMenor`: ordena la tabla por cantidad de fallos, descendente.
  - `mostrarResultado`: imprime la tabla.
- **Módulo lector**: abre `btmp`, recorre los registros y llama a `registrarFallo` por cada uno.
- **`main.c`**: coordina el flujo: iniciar tabla, leer, ordenar, mostrar.

Los tipos `tString` y `tVector` se definen con `typedef` para que las firmas de las funciones sean más legibles.

## Decisiones
- **Separación en módulos**: la tabla de conteo no sabe nada del formato de `btmp`, y el lector no sabe cómo se guarda el conteo. Cada parte se puede cambiar sin tocar la otra; esto se aprovecha en la proxima version (V2).
- **Tabla de tamaño fijo (`MAX_USUARIOS 1000`) dentro de un `struct` junto con la cantidad usada**: es la forma más simple de arrancar, sin gestión de memoria dinámica. Mantener la cantidad usada evita recorrer posiciones vacías.
- **Ordenamiento con `qsort`**: viene en la biblioteca estándar y solo requiere una función de comparación.

## Limitaciones
- La tabla admite como máximo 1000 usuarios distintos.
- Solo cuenta por usuario; no distingue desde qué IP vino cada intento.
- Cada fallo busca al usuario recorriendo la tabla, lo que es suficiente para 1000 entradas pero no escalaría a tablas grandes.

## Pruebas
Se prueba con `tests/prueba.dat`, un archivo con registros en el mismo formato que `btmp`, para no depender de los datos reales del sistema ni de permisos de root.