#include <stdio.h>    
#include <string.h>   
#include <stdlib.h>   
#include "conteo.h" 


void iniciarTabla(tTabla *t){
    t->cantidad = 0;
}
int buscarUsuario(const tTabla *t, const char *usuario){
  int i;
  for(i =0; i < t->cantidad; i++){
    if(strcmp(t->entradas[i].usuario, usuario) == 0){
       return i;
    }
    
  }
  return -1;
}
int  registrarFallo(tTabla *t, const char *usuario){
    int pos = buscarUsuario(t, usuario);

    if (pos != -1){
        t->entradas[pos].fallos++;
        return 1;
    }
    else{
        if (t->cantidad >= MAX_USUARIOS){
            return 0;
        }
        else{
            strncpy(t->entradas[t->cantidad].usuario, usuario, LONG_USUARIO - 1);
            t->entradas[t->cantidad].usuario[LONG_USUARIO - 1] = '\0';
            t->entradas[t->cantidad].fallos = 1;
            t->cantidad++;
            return 1;
        }
    }
}
static int comparar(const void *a, const void *b){
    const tEntrada *x = a;
    const tEntrada *y = b;
    return y->fallos - x->fallos;
}
void ordenarMayorMenor(tTabla *t){
    qsort(t->entradas, t->cantidad, sizeof (tEntrada), comparar);
}
void mostrarResultado(const tTabla *t){
    int i;

    for (i = 0; i < t->cantidad; i++ ){
        printf("%-32s", t->entradas[i].usuario);
        printf("%d\n", t->entradas[i].fallos);
    }
    if(t->cantidad == 0){
        printf(" sin intentos fallidos");
    }
}