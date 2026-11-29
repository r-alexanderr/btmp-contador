# btmp-contador

Programa en C que lee el archivo de intentos de login fallidos de Linux (`/var/log/btmp`) y cuenta cuántos fallos tuvo cada usuario, mostrando el resultado ordenado de mayor a menor.

## Versiones

- v1: conteo de fallos por usuario con tabla de tamaño fijo.
- v2: conteo por IP y tabla dinámica con `realloc`.

## Sobre este proyecto

Proyecto de aprendizaje desarrollado por versiones, cada una en su propio commit. 
El diseño y la lógica central los escribí yo; usé IA como apoyo para revisar código, entender errores y consultar cómo se parsea `struct utmp`.
