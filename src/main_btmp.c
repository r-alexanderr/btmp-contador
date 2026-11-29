#include <stdio.h>
#include "conteo.h"
#include "leer_btmp.h"

int main(int argc, char *argv[]){
    tTabla tabla;
    const char *ruta = (argc > 1) ? argv[1] : "/var/log/btmp";
    int n;

    iniciarTabla(&tabla);
    n = cargarDesdeBtmp(ruta, &tabla);

    if (n < 0){
        printf("No se pudo abrir %s (¿usaste sudo?)\n", ruta);
        return 1;
    }

    ordenarMayorMenor(&tabla);
    mostrarResultado(&tabla);
    return 0;
}