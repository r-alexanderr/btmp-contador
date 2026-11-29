#ifndef LEER_BTMP_H
#define LEER_BTMP_H

#include "conteo.h"

/* Devuelve la cantidad de registros leídos, o -1 si no pudo abrir el archivo */
int cargarDesdeBtmp(const char *ruta, tTabla *t);

#endif