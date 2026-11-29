/* generar_prueba.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <utmp.h>


typedef struct{
    const char *usuario;
    const char *host;
}tIntento;


void inicializar();
void grabarArchivoPrueba();
void finalizar();

struct utmp armarRegistro(tIntento intento);


FILE* pruebaArch; 

int main(){
    inicializar();
    grabarArchivoPrueba();
    finalizar();
    return 0;
}


void inicializar(){
 
    pruebaArch = fopen("prueba.dat", "wb");

    if(pruebaArch == NULL){
        printf("No se pudo crear prueba.dat\n");
        exit(EXIT_FAILURE);
    }

    printf("Archivo creado!\n");
}

void grabarArchivoPrueba(){
    tIntento datos[] = {
        {"root",  "10.0.0.5"},
        {"root",  "10.0.0.5"},
        {"admin", "192.168.1.20"},
        {"root",  "10.0.0.5"},
        {"pepe",  "172.16.0.9"},
        {"admin", "192.168.1.20"}
    };
    int n = sizeof(datos) / sizeof(datos[0]);
    int i;

    for(i = 0; i < n; i++){
        struct utmp reg = armarRegistro(datos[i]);
        fwrite(&reg, sizeof(struct utmp), 1, pruebaArch);
    }

    printf("%d registros grabados!\n", n);
}

void finalizar(){
    // cerrar el archivo
    fclose(pruebaArch);
    printf("\nArchivo cerrado.\n");
}

struct utmp armarRegistro(tIntento intento){
    struct utmp reg;

    memset(&reg, 0, sizeof(reg));   // sin basura en los campos que no completo
    strncpy(reg.ut_user, intento.usuario, sizeof(reg.ut_user) - 1);
    strncpy(reg.ut_host, intento.host, sizeof(reg.ut_host) - 1);
    reg.ut_tv.tv_sec = (int)time(NULL);
    return reg;
}