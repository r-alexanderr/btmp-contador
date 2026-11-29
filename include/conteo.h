#ifndef CONTEO_H
#define CONTEO_H

#define LONG_USUARIO 33      /* 32 de ut_user + '\0' */
#define MAX_USUARIOS 1000

typedef char tString[LONG_USUARIO];

typedef struct {
    tString usuario;
    int     fallos;
} tEntrada;

typedef tEntrada tVector[MAX_USUARIOS];

typedef struct {
    tVector entradas;
    int     cantidad;        /* entradas usadas */
} tTabla;

void iniciarTabla(tTabla *t);                        /* cantidad = 0 */
int  registrarFallo(tTabla *t, const char *usuario); /* 1 = ok, 0 = tabla llena */
int  buscarUsuario(const tTabla *t, const char *usuario); /* posición o -1 */
void ordenarMayorMenor(tTabla *t);
void mostrarResultado(const tTabla *t);

#endif

