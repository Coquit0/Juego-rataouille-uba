#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "restaurant.h"

int main(){
    srand((unsigned)time(NULL));
    char accion = ' ';
    bool accion_valida = false;
    juego_t juego;
    inicializar_juego(&juego);
    while (estado_juego(juego) == 0){
        system("clear");
        accion_valida = false;
        mostrar_juego(juego);
        while (!accion_valida){
            scanf(" %c", &accion);
            if (accion == 'W' || accion == 'A' || accion == 'S' || accion == 'D' || accion == 'O' || accion == 'P' || accion == 'T'){
                accion_valida = true;
            }
            printf("Opcion invalida \n");
        }
        realizar_jugada(&juego, accion);
    }
    destruir_juego(&juego);
    return 0;
}