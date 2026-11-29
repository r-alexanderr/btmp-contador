#include <stdio.h>
#include <string.h>
#include <utmp.h>
#include "leer_btmp.h"

int cargarDesdeBtmp(const char *ruta, tTabla *t){
    FILE *f = fopen(ruta, "rb");
    struct utmp reg;
    tString nombre;
    int leidos = 0;

    if (f == NULL){
        return -1;
    }

    while (fread(&reg, sizeof(struct utmp), 1, f) == 1){
        strncpy(nombre, reg.ut_user, LONG_USUARIO - 1);
        nombre[LONG_USUARIO - 1] = '\0';
        registrarFallo(t, nombre);
        leidos++;
    }

    fclose(f);
    return leidos;
}