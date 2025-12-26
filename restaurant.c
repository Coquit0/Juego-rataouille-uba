#include <stdio.h>
#include <stdlib.h>
#include "restaurant.h"

const long int MAX_DINERO = 150000;
const int DINERO_MONEDA = 1000;
const int MAX_MOVIMIENTOS = 200;
const int DINERO_MESAS_GRANDE = 20000;
const int DINERO_MESAS_CHICA = 5000;
const int TOPE_MESAS = 10;
const int ID_INCIAL = -1;
const int COMENSALES_INICIALES = 0;
const int PACIENCIA_INICIAL = 0;
const int CANTIDAD_PATINES_INICIAL = 0;
const int CANTIDAD_PEDIDOS_INICIAL = 0;
const int CANTIDAD_BANDEJA_INICIAL = 0;
const int CANTIDAD_PLATOS = 0;
const int MOV_INICIALES = 0;
const int DINERO_INICIAL = 0;
const int PREPARACION_MILA = 30;
const int PREPARACION_HAMB = 15;
const int PREPARACION_PARR = 20;
const int PREPARACION_RATA = 25;
const int MOV_CUCARACHAS = 25;
const int MOV_COMENSALES = 15;
const int TOPE_HERRAMIENTAS = 14;
const int TOPE_OBSTACULOS = 5;
const int LUGARES_MESAS_GRANDES = 4;
const int LUGARES_MESAS_CHICAS = 1;
const int MAX_CUATRO_MESAS_JUNTAS = 4;
const int MAX_CHARCOS = 5;
const int MAX_CUCARACHAS = 0;
const int PRIMERA_COMIDA = 1;
const int CUARTA_COMIDA = 4;
const int MIN_PERSONAS = 1;
const int MAX_PERSONAS = 4;
const int MAX_PACIENCIA = 200;
const int MIN_PACIENCIA = 100;
const int INDICE_MOPA = 0;
const int DISTANCIAS_CUCARACHAS = 2;
const int DISTANCIA_MESAS = 1;
const char MOV_ARRIBA = 'W';
const char MOV_ABAJO = 'S';
const char MOV_DERECHA = 'D';
const char MOV_IZQUIERDA = 'A';
const char TIPO_MONEDA = 'M';
const char TIPO_PATINES = 'P';
const char TIPO_MOPA = 'O';
const char TIPO_CHARCO = 'H';
const char TIPO_MESA = 'T';
const char TIPO_MESA_OCUPADO = 'X';
const char TIPO_COCINA = 'C';
const char TIPO_VACIO = ' ';
const char TIPO_MOZO = 'L';
const char TIPO_PEDIDO = 'T';
const char TIPO_CUCARACHA = 'U';
const char MILANESA = 'M';
const char HAMBURGUESA = 'H';
const char PARRILLA = 'P';
const char RATATOUILLE = 'R';

#define MAX_PATINES 5
#define MAX_MONEDAS 8
#define MAX_MOPA 1

//Pre: Previamente se debe utilizar una iteracion para todas la mesas
//Post: Al cumplise estas condiciones, Linguini podra agarra la mopa
bool condicion_agarrar_mopa(juego_t *juego, int k){
    return !(juego->mozo.tiene_mopa) && (juego->mozo.posicion.fil == juego->herramientas[k].posicion.fil && juego->mozo.posicion.col == juego->herramientas[k].posicion.col && juego->herramientas[k].tipo == 'O');
}
//Pre: Previamente se debe utilizar una iteracion para todos los obstaculos
//Post: Al cumplise estas condiciones, Linguini podra dejar la mopa
bool condicion_soltar_mopa(juego_t *juego, int i){    
    return juego->mozo.tiene_mopa && !((juego->mozo.posicion.fil == juego->obstaculos[i].posicion.fil && juego->mozo.posicion.col == juego->obstaculos[i].posicion.col) || (juego->mozo.posicion.fil == juego->herramientas[i].posicion.fil && juego->mozo.posicion.col == juego->herramientas[i].posicion.col) || (juego->mozo.posicion.fil == juego->cocina.posicion.fil && juego->mozo.posicion.col == juego->cocina.posicion.col));
}
//Pre: Previamente se debe usar una iteracion para las mesas
//Post: El mozo no podra subirse a las mesas, si cumple estas condiciones
bool condicion_no_subirse_mesas(juego_t * juego, int direccion_fila, int direccion_col, int iteracion){
    return juego->mozo.posicion.fil == juego->mesas[iteracion].posicion->fil + direccion_fila && juego->mozo.posicion.col == juego->mesas[iteracion].posicion->col + direccion_col;
}
//Pre: Previamente se deben usar dos iteracion para las mesas chicas y otra para las mesas grandes
//Post: El mozo no podra subirse a las mesas, si cumple estas condiciones
bool condicion_no_subierse_mesas_grandes(juego_t * juego, int direccion_fila, int direccion_col, int iteracion, int iteracion_2){
    return juego->mozo.posicion.fil == juego->mesas[iteracion].posicion[iteracion_2].fil + direccion_fila && juego->mozo.posicion.col == juego->mesas[iteracion].posicion[iteracion_2].col + direccion_col;
}
//Pre: Recibir una matriz que representa el terreno del juego y contiene informacion del mismo
//Post: Condicion que debe cumplir el while que esta adentro de la funcion "no_repetir_mesas_individuales", para que las mesas tengan margenes
bool margenes_mesas_individuales(char restaurante[MAX_FILAS][MAX_COLUMNAS], int mesa_fila, int mesa_col){
    return restaurante [mesa_fila + 1][mesa_col] == TIPO_MESA || restaurante [mesa_fila + 2][mesa_col] == TIPO_MESA || restaurante [mesa_fila + 2][mesa_col + 1] == TIPO_MESA || restaurante [mesa_fila + 2][mesa_col - 1] == TIPO_MESA || restaurante [mesa_fila - 2][mesa_col] == TIPO_MESA || restaurante [mesa_fila - 2][mesa_col + 1] == TIPO_MESA || restaurante [mesa_fila - 2][mesa_col - 1] == TIPO_MESA || restaurante [mesa_fila][mesa_col + 2] == TIPO_MESA || restaurante [mesa_fila + 1][mesa_col + 2] == TIPO_MESA || restaurante [mesa_fila - 1][mesa_col + 2] == TIPO_MESA || restaurante [mesa_fila][mesa_col - 2] == TIPO_MESA || restaurante [mesa_fila + 1][mesa_col - 2] == TIPO_MESA || restaurante [mesa_fila - 1][mesa_col - 2] == TIPO_MESA || restaurante [mesa_fila][mesa_col - 1] == TIPO_MESA || restaurante [mesa_fila][mesa_col + 1] == TIPO_MESA || restaurante [mesa_fila - 1][mesa_col] == TIPO_MESA || restaurante [mesa_fila + 1][mesa_col + 1] == TIPO_MESA  || restaurante [mesa_fila - 1][mesa_col + 1] == TIPO_MESA  || restaurante [mesa_fila - 1][mesa_col - 1] == TIPO_MESA || restaurante [mesa_fila + 1][mesa_col - 1] == TIPO_MESA;
}
//Pre: Recibir una matriz que representa el terreno del juego y contiene informacion del mismo
//Post: Condicion que debe cumplir el while que esta adentro de la funcion "no_repetir_mesas_individuales", para que las mesas tengan margenes
bool margenes_mesas_juntas(char restaurante[MAX_FILAS][MAX_COLUMNAS], int mesa_fila, int mesa_col, int mesa_fila_1, int mesa_col_1, int mesa_fila_2, int mesa_col_2 , int mesa_fila_3, int mesa_col_3){
    return restaurante [mesa_fila][mesa_col - 1] != TIPO_VACIO || restaurante [mesa_fila - 1][mesa_col - 1] != TIPO_VACIO ||restaurante [mesa_fila - 1][mesa_col] != TIPO_VACIO || restaurante [mesa_fila_1][mesa_col_1 + 1] != TIPO_VACIO || restaurante [mesa_fila_1 - 1][mesa_col_1 + 1] != TIPO_VACIO || restaurante [mesa_fila_1 - 1][mesa_col_1] != TIPO_VACIO || restaurante [mesa_fila_2][mesa_col_2 - 1] != TIPO_VACIO || restaurante [mesa_fila_2 + 1][mesa_col_2 - 1] != TIPO_VACIO || restaurante [mesa_fila_2 + 1][mesa_col_2] != TIPO_VACIO || restaurante [mesa_fila_3][mesa_col_3 + 1] != TIPO_VACIO || restaurante [mesa_fila_3 + 1][mesa_col_3] != TIPO_VACIO || restaurante [mesa_fila_3 + 1][mesa_col_3 + 1] != TIPO_VACIO ;
}
//Pre: El rango maximo no puede ser negativo y no darle mucha importancia al 'x' si no es una posicion de una mesa
//Post: Asigna un numero random, dependiendo del rango que se ponga
int aleatorio(int fila_o_col, int x, int y){
    return rand() % (fila_o_col + x) + y;
}
//Pre: "Cantidad_lugares" y "Comensales_ingresan" no deben ser negativos
//Post: Se les asignara una mesa a los comensales que vengan
void buscar_mesa(juego_t * juego, int cantidad_lugares, int comensales_ingresan){
    int i = 0;
    bool esta = false;
    while (!esta && (i < TOPE_MESAS)){
        if (juego->mesas[i].cantidad_comensales == 0 && juego->mesas[i].cantidad_lugares == cantidad_lugares){
            esta = true;
            juego->mesas[i].cantidad_comensales = comensales_ingresan;
            juego->mesas[i].cantidad_lugares -= comensales_ingresan;
            juego->mesas[i].paciencia = aleatorio(MAX_PACIENCIA, 0, MIN_PACIENCIA);
        }
        i++;
    }
}
//Pre: "Cantidad_lugares", "Comensales_ingresan" y "Comensales_ingresan_2" no deben ser negativos
//Post: Se les asignara una mesa a los comensales que vengan y si ninguna de las mesas individuales esta diponible, se les asignara una grande
void buscar_mesa_ind(juego_t * juego, int cantidad_lugares, int comensales_ingresan, int cantidad_lugares_2){
    int i = 0;
    bool esta = false;
    while (!esta && (i < TOPE_MESAS)){
        if (juego->mesas[i].cantidad_comensales == 0 && juego->mesas[i].cantidad_lugares == cantidad_lugares){
            esta = true;
            juego->mesas[i].cantidad_comensales = comensales_ingresan;
            juego->mesas[i].cantidad_lugares -= comensales_ingresan;
            juego->mesas[i].paciencia = aleatorio(MAX_PACIENCIA, 0, MIN_PACIENCIA);
        }
        i++;
    }
    if (!esta){
        i = 0;
        while (!esta && (i < TOPE_MESAS)){
            if (juego->mesas[i].cantidad_comensales == 0 && juego->mesas[i].cantidad_lugares == cantidad_lugares_2){
                esta = true;
                juego->mesas[i].cantidad_comensales = comensales_ingresan;
                juego->mesas[i].cantidad_lugares -= comensales_ingresan;
                juego->mesas[i].paciencia = aleatorio(MAX_PACIENCIA, 0, MIN_PACIENCIA);
            }
            i++;
        }
    }
    
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo
//Post: Asignara espacios vacios a todos los elementos de la matriz
void celdas_vacias(char restaurante[MAX_FILAS][MAX_COLUMNAS]){
    for (int i = 0; i < MAX_FILAS; i++){
        for (int j = 0; j < MAX_COLUMNAS; j++){
            restaurante[i][j] = TIPO_VACIO;
        }
    }
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo
//Post: La posicion y el caracter del registro se lo implementa en la matriz
void asignar_espacio(char restaurante [MAX_FILAS][MAX_COLUMNAS], int columna, int fila, char tipo){
    restaurante [fila][columna] = tipo;
}
//Pre: --
//Post: La paciencia de las mesas con comensales bajara mediante el mozo haga una accion de movimiento
void bajar_paciencia_mov(juego_t * juego){
    for (int i = 0; i < juego->cantidad_mesas; i++){   
        if (juego->mesas[i].cantidad_comensales != 0){
            juego->mesas[i].paciencia--;
        }
    }
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo, cualquier posicion de las mesas no puede ser negativo
//Post: Evitara que la posicion de cada uno de los registros se repita en las mesas 
void no_repetir_mesas_juntas(char restaurante [MAX_FILAS][MAX_COLUMNAS], int * mesa_fila, int * mesa_col, int * mesa_fila_1, int * mesa_col_1, int * mesa_fila_2, int * mesa_col_2, int * mesa_fila_3, int * mesa_col_3){
    while (restaurante [*mesa_fila][*mesa_col] != TIPO_VACIO || margenes_mesas_juntas(restaurante, *mesa_fila, *mesa_col, *mesa_fila_1,  *mesa_col_1, *mesa_fila_2, *mesa_col_2, *mesa_fila_3, *mesa_col_3)){
        *mesa_fila = aleatorio(MAX_FILAS, -2, 1);
        *mesa_col = aleatorio(MAX_COLUMNAS, -2, 1);
        *mesa_fila_1 = *mesa_fila;
        *mesa_col_1 = *mesa_col + 1;
        *mesa_fila_2 = *mesa_fila + 1;
        *mesa_col_2 = *mesa_col;
        *mesa_fila_3 = *mesa_fila + 1;
        *mesa_col_3 = *mesa_col + 1; 
    }
    asignar_espacio(restaurante, *mesa_col, *mesa_fila, TIPO_MESA);
    asignar_espacio(restaurante, *mesa_col_1, *mesa_fila_1, TIPO_MESA);
    asignar_espacio(restaurante, *mesa_col_2, *mesa_fila_2, TIPO_MESA);
    asignar_espacio(restaurante, *mesa_col_3, *mesa_fila_3, TIPO_MESA);
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo, cualquier posicion de los objetos no puede ser negativo
//Post: Evitara que la posicion de cada uno de los registros 
void no_repetir_posicion(char restaurante [MAX_FILAS][MAX_COLUMNAS], int * objeto_fila, int * objeto_col, char tipo){
    while (restaurante [*objeto_fila][*objeto_col] != TIPO_VACIO){
        *objeto_fila = aleatorio(MAX_FILAS, 0, 0);
        *objeto_col = aleatorio(MAX_COLUMNAS, 0, 0);
    }
    asignar_espacio(restaurante, *objeto_col, *objeto_fila, tipo);
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo, cualquier posicion de las mesas no puede ser negativo
//Post: Evitara que la posicion de cada uno de los registros se repita en las mesas individuales
void no_repetir_mesas_individuales(char restaurante [MAX_FILAS][MAX_COLUMNAS], int * mesa_fila, int * mesa_col){
    while ((restaurante [*mesa_fila][*mesa_col] != TIPO_VACIO) || margenes_mesas_individuales(restaurante, *mesa_fila, *mesa_col)){
        *mesa_fila = aleatorio(MAX_FILAS, -2, 1);
        *mesa_col = aleatorio(MAX_COLUMNAS, -2, 1);
    }
    asignar_espacio(restaurante, *mesa_col, *mesa_fila, TIPO_MESA);
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo
//Post: Se les asignara un lugar, a las mesas, en la matriz con sus determinadas caracteristicas
void asignar_espacio_mesas_juntas(juego_t juego, char restaurante[MAX_FILAS][MAX_COLUMNAS]){
    for (int i = 0; i < juego.cantidad_mesas; i++){
        if (i < MAX_CUATRO_MESAS_JUNTAS){
            for (int k = 0; k < MAX_CUATRO_MESAS_JUNTAS; k++){
                if (juego.mesas[i].cantidad_comensales == 0 || juego.movimientos == 1){
                    asignar_espacio(restaurante, juego.mesas[i].posicion[k].col, juego.mesas[i].posicion[k].fil, TIPO_MESA);
                }else{
                    asignar_espacio(restaurante, juego.mesas[i].posicion[k].col, juego.mesas[i].posicion[k].fil, TIPO_MESA_OCUPADO);
                }
            }
        }else if (i >= MAX_CUATRO_MESAS_JUNTAS && i < juego.cantidad_mesas){
            if (juego.mesas[i].cantidad_comensales == 0 || juego.movimientos == 1){
                asignar_espacio(restaurante, juego.mesas[i].posicion->col, juego.mesas[i].posicion->fil, TIPO_MESA);
            }else{
                asignar_espacio(restaurante, juego.mesas[i].posicion->col, juego.mesas[i].posicion->fil, TIPO_MESA_OCUPADO);
            }
        }
    }   
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo
//Post: Insertara a las herramientas en la matriz con sus respectivas caracteristicas
void asignar_espacio_herramientas(juego_t juego, char restaurante[MAX_FILAS][MAX_COLUMNAS]){
    for (int i = 0; i < juego.cantidad_herramientas; i++){
        asignar_espacio(restaurante, juego.herramientas[i].posicion.col, juego.herramientas[i].posicion.fil, juego.herramientas[i].tipo);
    }
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo
//Post: Inserta a los obstaculos en la matriz con sus respectivas caracteristicas
void asignar_espacio_obstaculos(juego_t juego, char restaurante[MAX_FILAS][MAX_COLUMNAS]){
    for (int j = 0; j < MAX_OBSTACULOS; j++){
        if(j < MAX_CHARCOS){
            asignar_espacio(restaurante, juego.obstaculos[j].posicion.col, juego.obstaculos[j].posicion.fil, juego.obstaculos[j].tipo);
        }else if (j >= MAX_CHARCOS && j < juego.cantidad_obstaculos){
            asignar_espacio(restaurante, juego.obstaculos[j].posicion.col, juego.obstaculos[j].posicion.fil, juego.obstaculos[j].tipo);
        }
    }
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo
//Post: Inicializa las caracteristicas generales del juego
void inicializar_juego_general(juego_t * juego, char restaurante[MAX_FILAS][MAX_COLUMNAS]){
    juego->cantidad_mesas = TOPE_MESAS;
    juego->cantidad_herramientas = TOPE_HERRAMIENTAS;
    juego->cantidad_obstaculos = TOPE_OBSTACULOS;
    juego->movimientos = MOV_INICIALES;
    juego->dinero = DINERO_INICIAL;
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo
//Post: Inicializa las mesas grandes y chicas del juego
void inicializar_mesas(juego_t * juego, char restaurante [MAX_FILAS][MAX_COLUMNAS]){
    for (int i = 0; i < juego->cantidad_mesas; i++){   
        if (i < MAX_CUATRO_MESAS_JUNTAS){
            juego->mesas[i].posicion[0].fil = aleatorio(MAX_FILAS, -2, 1);
            juego->mesas[i].posicion[0].col = aleatorio(MAX_COLUMNAS, -2, 1);
            juego->mesas[i].posicion[1].fil = juego->mesas[i].posicion[0].fil;
            juego->mesas[i].posicion[1].col = juego->mesas[i].posicion[0].col + 1;
            juego->mesas[i].posicion[2].fil = juego->mesas[i].posicion[0].fil + 1;
            juego->mesas[i].posicion[2].col = juego->mesas[i].posicion[0].col;
            juego->mesas[i].posicion[3].fil = juego->mesas[i].posicion[0].fil + 1;
            juego->mesas[i].posicion[3].col = juego->mesas[i].posicion[0].col + 1;                
            juego->mesas[i].cantidad_lugares = MAX_PERSONAS; 
            juego->mesas[i].cantidad_comensales = COMENSALES_INICIALES;
            juego->mesas[i].paciencia = PACIENCIA_INICIAL; 
            juego->mesas[i].pedido_tomado = false; 
            no_repetir_mesas_juntas(restaurante, &juego->mesas[i].posicion[0].fil, &juego->mesas[i].posicion[0].col, &juego->mesas[i].posicion[1].fil, &juego->mesas[i].posicion[1].col, &juego->mesas[i].posicion[2].fil, &juego->mesas[i].posicion[2].col, &juego->mesas[i].posicion[3].fil, &juego->mesas[i].posicion[3].col);
        }else if (i >= MAX_CUATRO_MESAS_JUNTAS && i < juego->cantidad_mesas){
            juego->mesas[i].posicion->fil = aleatorio(MAX_FILAS, -2, 1);
            juego->mesas[i].posicion->col = aleatorio(MAX_COLUMNAS, -2, 1);
            juego->mesas[i].cantidad_lugares = MIN_PERSONAS; 
            juego->mesas[i].cantidad_comensales = COMENSALES_INICIALES; 
            juego->mesas[i].paciencia = PACIENCIA_INICIAL; 
            juego->mesas[i].pedido_tomado = false; 
            no_repetir_mesas_individuales(restaurante, &juego->mesas[i].posicion->fil, &juego->mesas[i].posicion->col);
        }
    }
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo
//Post: Inicializa la cocina
void inicializar_cocina(juego_t * juego, char restaurante[MAX_FILAS][MAX_COLUMNAS]){
    juego->cocina.posicion.fil = aleatorio(MAX_FILAS, 0, 0);
    juego->cocina.posicion.col = aleatorio(MAX_COLUMNAS, 0, 0);
    juego->cocina.cantidad_preparacion = 0;
    juego->cocina.cantidad_listos = 0;
    juego->cocina.platos_preparacion = NULL;
    juego->cocina.platos_listos = NULL;
    no_repetir_posicion(restaurante, &juego->cocina.posicion.fil, &juego->cocina.posicion.col, TIPO_COCINA);
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo
//Post: Inicializa al mozo y algunas funciones del mismo
void inicializar_mozo(juego_t * juego, char restaurante[MAX_FILAS][MAX_COLUMNAS]){
    juego->mozo.posicion.fil = aleatorio(MAX_FILAS, 0, 0);
    juego->mozo.posicion.col = aleatorio(MAX_COLUMNAS, 0, 0);
    juego->mozo.cantidad_patines = CANTIDAD_PATINES_INICIAL;
    juego->mozo.cantidad_pedidos = CANTIDAD_PEDIDOS_INICIAL;
    juego->mozo.cantidad_bandeja = CANTIDAD_BANDEJA_INICIAL; 
    juego->mozo.tiene_mopa = false; 
    juego->mozo.patines_puestos = false;
    no_repetir_posicion(restaurante, &juego->mozo.posicion.fil, &juego->mozo.posicion.col, TIPO_MOZO);
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo
//Post: Inicializa los pedidos del mozo
void inicializar_pedidos_mozo(juego_t * juego, char restaurante[MAX_FILAS][MAX_COLUMNAS]){
    for (int i = 0; i < MAX_PEDIDOS; i++){
        juego->mozo.pedidos[i].id_mesa = ID_INCIAL; 
        juego->mozo.pedidos[i].tiempo_preparacion = 0; 
        juego->mozo.pedidos[i].cantidad_platos = 0;
        juego->mozo.pedidos[i].tiempo_preparacion = 0; 
        for (int j = 0; j < MAX_PLATOS; j++){
            juego->mozo.pedidos[i].platos[j] = TIPO_VACIO; 
        }
    }
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo
//Post: Inicializa las bandejas del mozo
void inicializar_bandeja_mozo(juego_t * juego, char restaurante[MAX_FILAS][MAX_COLUMNAS]){
    for (int i = 0; i < MAX_BANDEJA; i++){
        juego->mozo.bandeja[i].cantidad_platos = CANTIDAD_PLATOS; 
        juego->mozo.bandeja[i].id_mesa = ID_INCIAL; 
        juego->mozo.bandeja[i].tiempo_preparacion = 0; 
        for (int j = 0; j < MAX_PLATOS; j++){
            juego->mozo.bandeja[i].platos[j] = 0; 
        }
    }
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo
//Post: Inicializa todas las herramientas del juego
void inicializar_herramientas(juego_t * juego, char restaurante[MAX_FILAS][MAX_COLUMNAS]){
    for (int j = 0; j < juego->cantidad_herramientas; j++){
        if(j < MAX_MOPA){
            juego->herramientas[j].posicion.fil = aleatorio(MAX_FILAS, 0, 0);
            juego->herramientas[j].posicion.col = aleatorio(MAX_COLUMNAS, 0, 0);
            juego->herramientas[j].tipo = TIPO_MOPA;  
        }else if (j >= MAX_MOPA && j < (MAX_MOPA + MAX_MONEDAS)){
            juego->herramientas[j].posicion.fil = aleatorio(MAX_FILAS, 0, 0);
            juego->herramientas[j].posicion.col = aleatorio(MAX_COLUMNAS, 0, 0);
            juego->herramientas[j].tipo = TIPO_MONEDA;
        }else if (j >= (MAX_MOPA + MAX_MONEDAS) && j < (MAX_MOPA + MAX_MONEDAS + MAX_PATINES)){
            juego->herramientas[j].posicion.fil = aleatorio(MAX_FILAS, 0, 0);
            juego->herramientas[j].posicion.col = aleatorio(MAX_COLUMNAS, 0, 0);
            juego->herramientas[j].tipo = TIPO_PATINES;      
        }
        no_repetir_posicion(restaurante, &juego->herramientas[j].posicion.fil, &juego->herramientas[j].posicion.col, juego->herramientas[j].tipo);
    }
}
//Pre: Recibe una matriz que representa el terreno del juego y contiene informacion del mismo
//Post: Inicializa todos los obstaculos del juego
void inicializar_obstaculos(juego_t * juego, char restaurante[MAX_FILAS][MAX_COLUMNAS]){
    for (int j = 0; j < juego->cantidad_obstaculos; j++){
        if(j < MAX_CHARCOS){
            juego->obstaculos[j].posicion.fil = aleatorio(MAX_FILAS, 0, 0);
            juego->obstaculos[j].posicion.col = aleatorio(MAX_COLUMNAS, 0, 0);
            juego->obstaculos[j].tipo= TIPO_CHARCO;
        }else if (j >= MAX_CHARCOS && j < juego->cantidad_obstaculos){
            juego->obstaculos[j].posicion.fil = aleatorio(MAX_FILAS, 0, 0);
            juego->obstaculos[j].posicion.col = aleatorio(MAX_COLUMNAS, 0, 0);
            juego->obstaculos[j].tipo= TIPO_CUCARACHA;
        }
        no_repetir_posicion(restaurante, &juego->obstaculos[j].posicion.fil, &juego->obstaculos[j].posicion.col, juego->obstaculos[j].tipo);
    }
}
//Pre: --
//Post: Reduce el tiempo de preparacion de la comida en preparacion por cada movimiento hecho por el mozo
void platos_preparandose(juego_t * juego){
    for (int i = 0; i < juego->cocina.cantidad_preparacion; i++){
        juego->cocina.platos_preparacion[i].tiempo_preparacion--;
    }
}
//Pre: --
//Post: El personaje se movera para arriba
void accion_arriba(juego_t * juego, char accion){
    if (accion == MOV_ARRIBA && juego->mozo.posicion.fil != 0 && !juego->mozo.patines_puestos){
        for (int i = 0; i <= juego->cantidad_mesas; i++){
            for (int j = 0; j < MAX_CUATRO_MESAS_JUNTAS; j++){
                if (condicion_no_subirse_mesas(juego, 1, 0, i)){
                    juego->mozo.posicion.fil++;
                    juego->movimientos--;
                }else if (condicion_no_subierse_mesas_grandes(juego, 1, 0, i, j)){
                    juego->mozo.posicion.fil++;
                    juego->movimientos--;
                }
            }         
        }
        juego->mozo.posicion.fil--;
        juego->movimientos++;
        bajar_paciencia_mov(juego);
        platos_preparandose(juego);
    }
}
//Pre: --
//Post: El personaje se movera para abajo
void accion_abajo(juego_t * juego, char accion){
    if (accion == MOV_ABAJO && juego->mozo.posicion.fil != MAX_FILAS - 1 && !juego->mozo.patines_puestos){
        for (int i = 0; i <= juego->cantidad_mesas; i++){
            for (int j = 0; j < MAX_CUATRO_MESAS_JUNTAS; j++){
                if (condicion_no_subirse_mesas(juego, -1, 0, i)){
                    juego->mozo.posicion.fil--;
                    juego->movimientos--;
                }else if (condicion_no_subierse_mesas_grandes(juego, -1, 0, i, j)){
                    juego->mozo.posicion.fil--;
                    juego->movimientos--;
                }
            }
        }
        juego->mozo.posicion.fil++;
        juego->movimientos++;
        bajar_paciencia_mov(juego);
        platos_preparandose(juego);
    }
}
//Pre: --
//Post: El personaje se movera para la derecha
void accion_derecha(juego_t * juego, char accion){
    if (accion == MOV_DERECHA && juego->mozo.posicion.col != MAX_COLUMNAS - 1 && !juego->mozo.patines_puestos){
        for (int i = 0; i <= juego->cantidad_mesas; i++){
            for (int j = 0; j < MAX_CUATRO_MESAS_JUNTAS; j++){
                if (condicion_no_subirse_mesas(juego, 0, -1, i)){
                    juego->mozo.posicion.col--;
                    juego->movimientos--;
                }else if (condicion_no_subierse_mesas_grandes(juego, 0, -1, i, j)){
                    juego->mozo.posicion.col--;
                    juego->movimientos--;
                }
            }
        } 
        juego->mozo.posicion.col++;
        juego->movimientos++;
        bajar_paciencia_mov(juego);
        platos_preparandose(juego);
    }
}

//Pre: --
//Post: El personaje se movera para la izquierda
void accion_izquierda(juego_t * juego, char accion){
    if (accion == MOV_IZQUIERDA && juego->mozo.posicion.col != 0 && !juego->mozo.patines_puestos){
        for (int i = 0; i <= juego->cantidad_mesas; i++){
            for (int j = 0; j < MAX_CUATRO_MESAS_JUNTAS; j++){
                if (condicion_no_subirse_mesas(juego, 0, 1, i)){
                    juego->mozo.posicion.col++;
                    juego->movimientos--;
                }else if (condicion_no_subierse_mesas_grandes(juego, 0, 1, i, j)){
                    juego->mozo.posicion.col++;
                    juego->movimientos--;
                }
            }
        }
        juego->mozo.posicion.col--;
        juego->movimientos++;
        bajar_paciencia_mov(juego);
        platos_preparandose(juego);
    }
}
//Pre: --
//Post: El mozo al estar arriba de un charco con la mopa este se elimina del vector
void accion_limpiar_charco(juego_t * juego){
    for (int i = 0; i < juego->cantidad_obstaculos; i++){
        if (juego->mozo.tiene_mopa && (juego->mozo.posicion.fil == juego->obstaculos[i].posicion.fil && juego->mozo.posicion.col == juego->obstaculos[i].posicion.col && juego->obstaculos[i].tipo == TIPO_CHARCO)){
            for (int j = i; j < (juego->cantidad_obstaculos - 1); j++){
                juego->obstaculos[j] = juego->obstaculos[j + 1];
                juego->obstaculos[j].posicion.fil = juego->obstaculos[j + 1].posicion.fil;
                juego->obstaculos[j].posicion.col = juego->obstaculos[j + 1].posicion.col;
            }
            juego->cantidad_obstaculos--;
        }
    }
}

//Pre: --
//Post: El personaje agarra y suelta la mopa
void accion_mopa(juego_t * juego, char accion){
    if (accion == TIPO_MOPA){
        int k = 0;
        int i = 0;
        int esta = false;
        while ((!esta) && (i<juego->cantidad_herramientas)){
            if (juego->herramientas[i].tipo == TIPO_MOPA){
                esta = true;
                k = i;
            }
            i++;
        }
        if (condicion_agarrar_mopa(juego, k)){
            for (int j = k; j < (juego->cantidad_herramientas - 1); j++){
                juego->herramientas[j] = juego->herramientas[j + 1];
                juego->herramientas[j].posicion.fil = juego->herramientas[j + 1].posicion.fil;
                juego->herramientas[j].posicion.col = juego->herramientas[j + 1].posicion.col;
            }
            juego->cantidad_herramientas--;       
            juego->mozo.tiene_mopa = true;
        }else if (condicion_soltar_mopa(juego, k)){
            int i = 0;
            bool correcto = false;
            while ((juego->mozo.posicion.fil == juego->obstaculos[i].posicion.fil && juego->mozo.posicion.col == juego->obstaculos[i].posicion.col) || (juego->mozo.posicion.fil == juego->herramientas[i].posicion.fil && juego->mozo.posicion.col == juego->herramientas[i].posicion.col) || (juego->mozo.posicion.fil == juego->cocina.posicion.fil && juego->mozo.posicion.col == juego->cocina.posicion.col) || !correcto){
                if (i == juego->cantidad_herramientas){
                    juego->herramientas[juego->cantidad_herramientas].posicion.fil = juego->mozo.posicion.fil;
                    juego->herramientas[juego->cantidad_herramientas].posicion.col = juego->mozo.posicion.col;
                    juego->herramientas[juego->cantidad_herramientas].tipo = TIPO_MOPA;
                    juego->cantidad_herramientas++;
                    juego->mozo.tiene_mopa = false;
                    correcto = true;
                }else if ((juego->mozo.posicion.fil == juego->obstaculos[i].posicion.fil && juego->mozo.posicion.col == juego->obstaculos[i].posicion.col) || (juego->mozo.posicion.fil == juego->herramientas[i].posicion.fil && juego->mozo.posicion.col == juego->herramientas[i].posicion.col) || (juego->mozo.posicion.fil == juego->cocina.posicion.fil && juego->mozo.posicion.col == juego->cocina.posicion.col)){
                    correcto = true;
                }
                i++;
            }
        }   
    }
    accion_limpiar_charco(juego);
}
//Pre: --
//Post: El mozo (sin la mopa) se le suma 1000 pesos si este esta encima de una moneda, despues de agarrarlo este desaparece del vector
void accion_agarrar_moneda(juego_t * juego){
    for (int i = 0; i < juego->cantidad_herramientas; i++){
        if (!(juego->mozo.tiene_mopa) && (juego->mozo.posicion.fil == juego->herramientas[i].posicion.fil && juego->mozo.posicion.col == juego->herramientas[i].posicion.col && juego->herramientas[i].tipo == TIPO_MONEDA)){
            for (int j = i; j < (juego->cantidad_herramientas - 1); j++){
                juego->herramientas[j] = juego->herramientas[j + 1];
                juego->herramientas[j].posicion.fil = juego->herramientas[j + 1].posicion.fil;
                juego->herramientas[j].posicion.col = juego->herramientas[j + 1].posicion.col;
            }
            juego->cantidad_herramientas--;
            juego->dinero += DINERO_MONEDA;            
        }
    }
}
//Pre: --
//Post: El mozo (sin la mopa), si se encuentra en la misma posicion que un patin, se le suma uno a "juego->mozo.cantidad_patines" para que despues pueda usarlos
void accion_agarrar_patin(juego_t * juego){
    for (int i = 0; i < juego->cantidad_herramientas; i++){
        if (!(juego->mozo.tiene_mopa) && (juego->mozo.posicion.fil == juego->herramientas[i].posicion.fil && juego->mozo.posicion.col == juego->herramientas[i].posicion.col && juego->herramientas[i].tipo == TIPO_PATINES)){
            for (int j = i; j < (juego->cantidad_herramientas - 1); j++){
                juego->herramientas[j] = juego->herramientas[j + 1];
                juego->herramientas[j].posicion.fil = juego->herramientas[j + 1].posicion.fil;
                juego->herramientas[j].posicion.col = juego->herramientas[j + 1].posicion.col;
            }
            juego->cantidad_herramientas--;   
            juego->mozo.cantidad_patines++;        
        }
    }  
}
//Pre: --
//Post: Cada 25 movimientos aparecera una cucaracha que reducira la paciencia de las mesas a una distancia de 2
void aparicion_cucarachas(juego_t * juego, char accion){
    if (juego->movimientos % MOV_CUCARACHAS == 0 && juego->movimientos != 0 && accion != TIPO_MOPA && accion != TIPO_PEDIDO){
        juego->obstaculos[juego->cantidad_obstaculos].posicion.fil = aleatorio(MAX_FILAS, 0, 0);
        juego->obstaculos[juego->cantidad_obstaculos].posicion.col = aleatorio(MAX_COLUMNAS, 0, 0);
        juego->obstaculos[juego->cantidad_obstaculos].tipo = TIPO_CUCARACHA;
        for (int i = 0; i < juego->cantidad_herramientas; i++){
            while (((juego->obstaculos[juego->cantidad_obstaculos].posicion.fil - juego->mesas[i].posicion->fil) + (juego->obstaculos[juego->cantidad_obstaculos].posicion.col - juego->mesas[i].posicion->col)) == 0 || (juego->obstaculos[juego->cantidad_obstaculos].posicion.fil == juego->herramientas[i].posicion.fil && juego->obstaculos[juego->cantidad_obstaculos].posicion.col == juego->herramientas[i].posicion.col)){
                juego->obstaculos[juego->cantidad_obstaculos].posicion.fil = aleatorio(MAX_FILAS, 0, 0);
                juego->obstaculos[juego->cantidad_obstaculos].posicion.col = aleatorio(MAX_COLUMNAS, 0, 0);
            }
        }
        if ( juego->cantidad_obstaculos < MAX_OBSTACULOS){
            juego->cantidad_obstaculos++;
        }
    }
    for (int i = 0; i < juego->cantidad_mesas; i++){
        for (int j = 0; j < juego->cantidad_obstaculos; j++){
            //SE CAMBIO LA FIRMA DEL IF PARA Q LAS CUCARACHAS AFECTEN EN CUALQUIER RANGO <= 2
            if (juego->obstaculos[j].tipo == TIPO_CUCARACHA && juego->mesas[i].cantidad_comensales != 0 &&((juego->obstaculos[j].posicion.fil - juego->mesas[i].posicion->fil) + (juego->obstaculos[j].posicion.col - juego->mesas[i].posicion->col)) <= DISTANCIAS_CUCARACHAS &&((juego->mesas[i].posicion->fil - juego->obstaculos[j].posicion.fil) + (juego->mesas[i].posicion->col - juego->obstaculos[j].posicion.col)) <= DISTANCIAS_CUCARACHAS){
                juego->mesas[i].paciencia -= 2;
            }
        }
    }
}
//Pre: --
//Post: Cuando el mozo (sin la mopa) se encuentre en la misma posicion que una cucaracha, esta se elimina
void pisar_cucaracha(juego_t * juego){
    for (int i = 0; i < juego->cantidad_obstaculos; i++){
        if (!juego->mozo.tiene_mopa && (juego->mozo.posicion.fil == juego->obstaculos[i].posicion.fil && juego->mozo.posicion.col == juego->obstaculos[i].posicion.col && juego->obstaculos[i].tipo == TIPO_CUCARACHA)){            
            for (int j = i; j < (juego->cantidad_obstaculos - 1); j++){
                juego->obstaculos[j] = juego->obstaculos[j + 1];
                juego->obstaculos[j].posicion.fil = juego->obstaculos[j + 1].posicion.fil;
                juego->obstaculos[j].posicion.col = juego->obstaculos[j + 1].posicion.col;
            }
            juego->cantidad_obstaculos--;
        }
    }
}
//Pre: --
//Post: Cada 15 movimientos llegaran nuevos comensales, que veran si tienen una mesa para poder sentarse, de no tener una mesa disponible estos se van. 
void llegada_de_comesales(juego_t * juego){
    if (juego->movimientos % MOV_COMENSALES == 0 && juego->movimientos != 0){
        int comensales = aleatorio(MAX_PERSONAS, 0, MIN_PERSONAS);
        if (comensales > MIN_PERSONAS){
            buscar_mesa(juego, MAX_PERSONAS, comensales);
        }
        if (comensales == MIN_PERSONAS){                        
            buscar_mesa_ind(juego, MIN_PERSONAS, comensales, MAX_PERSONAS);
        }
    }
}
//Pre: --
//Post: Cuando la paciencia de una mesa llegue a 0 se iran todos los comensales de dicha mesa y no pagaran.
void paciencia_agotada(juego_t * juego){
    for (int i = 0; i < juego->cantidad_mesas; i++){
        if (i < MAX_CUATRO_MESAS_JUNTAS && juego->mesas[i].paciencia == 0){
            juego->mesas[i].cantidad_comensales = COMENSALES_INICIALES;
            juego->mesas[i].cantidad_lugares = LUGARES_MESAS_GRANDES;
        }else if (i >= MAX_CUATRO_MESAS_JUNTAS && juego->mesas[i].paciencia == 0){
            juego->mesas[i].cantidad_comensales = COMENSALES_INICIALES;
            juego->mesas[i].cantidad_lugares = LUGARES_MESAS_CHICAS;
        }
    }
}
//Pre: --
//Post: Cuando el mozo (sin mopa) se encuentre en la misma posicion que un charco y tiene una bandeja con los pedidos, estos pedidos y los comesales de la mesa se eliminan
void resbalar_charco(juego_t * juego){
    for (int i = 0; i < juego->cantidad_obstaculos; i++){
        if ((juego->mozo.posicion.fil == juego->obstaculos[i].posicion.fil && juego->mozo.posicion.col == juego->obstaculos[i].posicion.col) && juego->obstaculos[i].tipo == TIPO_CHARCO && !juego->mozo.tiene_mopa && juego->mozo.cantidad_bandeja > 0){
            for (int u = 0; u < juego->mozo.cantidad_bandeja; u++){
                juego->mesas[juego->mozo.bandeja[u].id_mesa].paciencia = PACIENCIA_INICIAL;
                juego->mozo.bandeja[u].tiempo_preparacion = 0; 
                for (int j = 0; j < juego->mozo.bandeja[u].cantidad_platos; j++){
                    juego->mozo.bandeja[i].platos[j] = ' '; 
                }
                juego->mozo.bandeja[u].cantidad_platos = CANTIDAD_PLATOS; 
            }
            juego->mozo.cantidad_bandeja = CANTIDAD_BANDEJA_INICIAL;
        }
    }
}
//Pre: --
//Post: Al tocar la 'P' se cambia el valor de 'juego->mozo.patines_puestos' a true, si tene patines en el inventario
void accion_patin(juego_t * juego, char accion){
    if (juego->mozo.cantidad_patines > 0 && accion == TIPO_PATINES && !juego->mozo.tiene_mopa){
        juego->mozo.patines_puestos = true;
    }
}
//Pre: "tipo_preparacion_actual", "tiempo_comida", "iteracion" e "indice" no pueden ser numeros negativos
//Post: Al tocar la 'P' se cambia el valor de 'juego->mozo.patines_puestos' a true, si tene patines en el inventario
void menu_pedidos(juego_t * juego, int indice, int iteracion, char comida, int * tipo_preparacion_actual, int tiempo_comida){
    juego->mozo.pedidos[indice].platos[iteracion] = comida;
    if (*tipo_preparacion_actual < tiempo_comida){
        *tipo_preparacion_actual = tiempo_comida;
    }
}
//Pre: --
//Post: Al tocar la 'T' a una mesa a una distancia de 1 el moso guardara el pedido de los comensales
void accion_pedidos(juego_t * juego, char accion){ 
    if (accion == TIPO_PEDIDO && !juego->mozo.tiene_mopa){
        int tipo_preparacion_actual = 0;
        for (int i = 0; i < juego->cantidad_mesas; i++){
            for (int j = 0; j < MAX_CUATRO_MESAS_JUNTAS; j++){
                if ((((((juego->mozo.posicion.fil - juego->mesas[i].posicion->fil) + (juego->mozo.posicion.col - juego->mesas[i].posicion->col)) == DISTANCIA_MESAS || ((juego->mozo.posicion.fil - juego->mesas[i].posicion[j].fil) + (juego->mozo.posicion.col - juego->mesas[i].posicion[j].col)) == DISTANCIA_MESAS) || (((juego->mesas[i].posicion->fil - juego->mozo.posicion.fil) + (juego->mesas[i].posicion->col - juego->mozo.posicion.col)) == DISTANCIA_MESAS || ((juego->mesas[i].posicion[j].fil - juego->mozo.posicion.fil) + (juego->mesas[i].posicion[j].col - juego->mozo.posicion.col)) == DISTANCIA_MESAS))) && (!juego->mesas[i].pedido_tomado && (juego->mesas[i].cantidad_comensales > 0))){
                    if (juego->mozo.cantidad_pedidos < MAX_PEDIDOS){
                        juego->mozo.cantidad_pedidos++;
                        int indice = juego->mozo.cantidad_pedidos - 1;
                        juego->mozo.pedidos[indice].id_mesa = i;
                        for (int p = 0; p < juego->mesas[i].cantidad_comensales; p++){
                            int comida_menu = aleatorio(CUARTA_COMIDA, 0, PRIMERA_COMIDA);
                            if (comida_menu == 1){
                                menu_pedidos(juego, indice, p, MILANESA, &tipo_preparacion_actual, PREPARACION_MILA);
                            }else if(comida_menu == 2){
                                menu_pedidos(juego, indice, p, HAMBURGUESA, &tipo_preparacion_actual, PREPARACION_HAMB);
                            }else if (comida_menu == 3){
                                menu_pedidos(juego, indice, p, PARRILLA, &tipo_preparacion_actual, PREPARACION_PARR);
                            }else{
                                menu_pedidos(juego, indice, p, RATATOUILLE, &tipo_preparacion_actual, PREPARACION_RATA);
                            }
                        }
                        juego->mozo.pedidos[indice].tiempo_preparacion = tipo_preparacion_actual;
                        juego->mozo.pedidos[indice].cantidad_platos = juego->mesas[i].cantidad_comensales; 
                        juego->mesas[i].pedido_tomado = true;
                    }    
                }
            }
        }
    }
}
//Pre: --
//Post: Cuando el mozo tenga pedidos y se dirija a la cocina, se creara o modificara el vector dinamico "juego->cocina.platos_preparacion" y todo el struct de pedidos se reiniciara
void cocina_preparacion(juego_t * juego){
    if ((juego->mozo.posicion.fil == juego->cocina.posicion.fil && juego->mozo.posicion.col == juego->cocina.posicion.col) && juego->mozo.cantidad_pedidos > 0 && !juego->mozo.tiene_mopa){
        juego->cocina.cantidad_preparacion += juego->mozo.cantidad_pedidos;
        juego->cocina.platos_preparacion = (pedido_t*)realloc(juego->cocina.platos_preparacion, (sizeof(pedido_t) * (size_t)juego->cocina.cantidad_preparacion));
        if (juego->cocina.platos_preparacion != NULL){
            for (int i = (juego->cocina.cantidad_preparacion - juego->mozo.cantidad_pedidos); i < juego->cocina.cantidad_preparacion; i++){
                for (int j = 0; j < juego->mozo.pedidos[i - (juego->cocina.cantidad_preparacion - juego->mozo.cantidad_pedidos)].cantidad_platos; j++){
                    juego->cocina.platos_preparacion[i].platos[j] = juego->mozo.pedidos[i - (juego->cocina.cantidad_preparacion - juego->mozo.cantidad_pedidos)].platos[j];
                }
                juego->cocina.platos_preparacion[i].id_mesa = juego->mozo.pedidos[i - (juego->cocina.cantidad_preparacion - juego->mozo.cantidad_pedidos)].id_mesa;
                juego->cocina.platos_preparacion[i].cantidad_platos = juego->mozo.pedidos[i - (juego->cocina.cantidad_preparacion - juego->mozo.cantidad_pedidos)].cantidad_platos;
                juego->cocina.platos_preparacion[i].tiempo_preparacion = juego->mozo.pedidos[i - (juego->cocina.cantidad_preparacion - juego->mozo.cantidad_pedidos)].tiempo_preparacion;
            }
                juego->mozo.cantidad_pedidos = CANTIDAD_PEDIDOS_INICIAL;
            for (int i = 0; i < MAX_PEDIDOS; i++){
                juego->mozo.pedidos[i].cantidad_platos = CANTIDAD_PLATOS;
                juego->mozo.pedidos[i].id_mesa = -1;
                juego->mozo.pedidos[i].tiempo_preparacion = 0;
                for (int j = 0; j < MAX_PLATOS; j++){
                    juego->mozo.pedidos[i].platos[j] = TIPO_VACIO;
                }
            }
        }
    }
}
//Pre: --
//Post: Cuando un elemento del vector "juego->cocina.platos_preparacion" llegue su preparacion a 0, esta mismo pasara a otro vector dinamico "juego->cocina.platos_listos" para que le mozo pueda agarrar dicha comida y poder entregarla
void cocina_finalizado(juego_t * juego){
    for (int i = 0; i < juego->cocina.cantidad_preparacion; i++){
        if (juego->cocina.platos_preparacion[i].tiempo_preparacion <= 0){
            juego->cocina.cantidad_listos ++;
            juego->cocina.platos_listos = (pedido_t*)realloc(juego->cocina.platos_listos, (sizeof(pedido_t) * (size_t)juego->cocina.cantidad_listos));
            if (juego->cocina.platos_listos != NULL){
                juego->cocina.platos_listos[juego->cocina.cantidad_listos - 1].id_mesa = juego->cocina.platos_preparacion[i].id_mesa;
                juego->cocina.platos_listos[juego->cocina.cantidad_listos - 1].cantidad_platos = juego->cocina.platos_preparacion[i].cantidad_platos;
                juego->cocina.platos_listos[juego->cocina.cantidad_listos - 1].tiempo_preparacion = juego->cocina.platos_preparacion[i].tiempo_preparacion;
                for (int j = 0; j < juego->cocina.platos_preparacion[i].cantidad_platos; j++){
                    juego->cocina.platos_listos[juego->cocina.cantidad_listos - 1].platos[j] = juego->cocina.platos_preparacion[i].platos[j];
                }
                for (int k = i; k < (juego->cocina.cantidad_preparacion - 1); k++){
                    juego->cocina.platos_preparacion[k].id_mesa = juego->cocina.platos_preparacion[k + 1].id_mesa;
                    juego->cocina.platos_preparacion[k].cantidad_platos = juego->cocina.platos_preparacion[k + 1].cantidad_platos;
                    juego->cocina.platos_preparacion[k].tiempo_preparacion = juego->cocina.platos_preparacion[k + 1].tiempo_preparacion;
                    for (int j = 0; j < juego->cocina.platos_preparacion[k + 1].cantidad_platos; j++){
                        juego->cocina.platos_preparacion[k].platos[j] = juego->cocina.platos_preparacion[k + 1].platos[j];
                    }
                }
                juego->cocina.cantidad_preparacion--;
                juego->cocina.platos_preparacion = (pedido_t*)realloc(juego->cocina.platos_preparacion, (sizeof(pedido_t) * (size_t)juego->cocina.cantidad_preparacion));
            }
        }    
    }
}
//Pre: --
//Post: Cuando un pedido este listo y el mozo pueda ir a buscarlos, el elemento del vector "juego->cocina.platos_listos" pasara a la bandeja del mozo.
void pedidos_bandeja(juego_t * juego){
    if ((juego->mozo.posicion.fil == juego->cocina.posicion.fil && juego->mozo.posicion.col == juego->cocina.posicion.col) && juego->cocina.cantidad_listos > 0 && !juego->mozo.tiene_mopa){
        if (juego->mozo.cantidad_bandeja < MAX_BANDEJA){
            while (juego->mozo.cantidad_bandeja < MAX_BANDEJA && juego->cocina.cantidad_listos > 0){
                juego->mozo.bandeja[juego->mozo.cantidad_bandeja].id_mesa = juego->cocina.platos_listos[0].id_mesa;
                juego->mozo.bandeja[juego->mozo.cantidad_bandeja].tiempo_preparacion = juego->cocina.platos_listos[0].tiempo_preparacion;
                juego->mozo.bandeja[juego->mozo.cantidad_bandeja].cantidad_platos = juego->cocina.platos_listos[0].cantidad_platos;
                for (int j = 0; j < juego->mozo.bandeja[juego->mozo.cantidad_bandeja].cantidad_platos; j++){
                    juego->mozo.bandeja[juego->mozo.cantidad_bandeja].platos[j] = juego->cocina.platos_listos[0].platos[j];
                }
                juego->mozo.cantidad_bandeja++;
                for (int k = 0; k < (juego->cocina.cantidad_listos - 1); k++){
                    juego->cocina.platos_listos[k].id_mesa = juego->cocina.platos_listos[k + 1].id_mesa;
                    juego->cocina.platos_listos[k].tiempo_preparacion = juego->cocina.platos_listos[k + 1].tiempo_preparacion;
                    juego->cocina.platos_listos[k].cantidad_platos = juego->cocina.platos_listos[k + 1].cantidad_platos;
                    for (int j = 0; j < juego->cocina.platos_listos[k + 1].cantidad_platos; j++){
                        juego->cocina.platos_listos[k].platos[j] = juego->cocina.platos_listos[k + 1].platos[j];
                    }
                }
                juego->cocina.cantidad_listos--;
            }
            if (juego->cocina.cantidad_listos <= 0){
                juego->cocina.cantidad_listos = 0;
            }
            juego->cocina.platos_listos = (pedido_t*)realloc(juego->cocina.platos_listos, (sizeof(pedido_t) * (size_t)juego->cocina.cantidad_listos));  
        }
    }    
}
//Pre: --
//Post: Si el mozo tiene una bandeja con comida, este mismo se debe dirigir a la mesa correspondiente para poder entregar la comida y recibir su pago
void entregar_comida(juego_t * juego){
    for (int i = 0; i < juego->cantidad_mesas; i++){
        for (int j = 0; j < MAX_CUATRO_MESAS_JUNTAS; j++){
            for (int k = 0; k < MAX_BANDEJA; k++){
                if ((((((juego->mozo.posicion.fil - juego->mesas[i].posicion->fil) + (juego->mozo.posicion.col - juego->mesas[i].posicion->col)) == DISTANCIA_MESAS || ((juego->mozo.posicion.fil - juego->mesas[i].posicion[j].fil) + (juego->mozo.posicion.col - juego->mesas[i].posicion[j].col)) == DISTANCIA_MESAS) || (((juego->mesas[i].posicion->fil - juego->mozo.posicion.fil) + (juego->mesas[i].posicion->col - juego->mozo.posicion.col)) == DISTANCIA_MESAS || ((juego->mesas[i].posicion[j].fil - juego->mozo.posicion.fil) + (juego->mesas[i].posicion[j].col - juego->mozo.posicion.col)) == DISTANCIA_MESAS))) && juego->mozo.bandeja[k].id_mesa == i && !juego->mozo.tiene_mopa && juego->mozo.cantidad_bandeja > 0){
                    if (juego->mesas[i].cantidad_comensales == 1){
                        juego->dinero += DINERO_MESAS_CHICA;
                        juego->mesas[i].cantidad_comensales = COMENSALES_INICIALES;
                    }else if (juego->mesas[i].cantidad_comensales >= 1){
                        juego->dinero += DINERO_MESAS_GRANDE;
                        juego->mesas[i].cantidad_comensales = COMENSALES_INICIALES;
                    }
                    juego->mesas[i].paciencia = PACIENCIA_INICIAL; 
                    juego->mesas[i].pedido_tomado = false;
                    for (int o = 0; o < (juego->mozo.cantidad_bandeja - 1); o++){
                        juego->mozo.bandeja[o].id_mesa = juego->mozo.bandeja[o + 1].id_mesa;
                        juego->mozo.bandeja[o].tiempo_preparacion = juego->mozo.bandeja[o + 1].tiempo_preparacion;
                        juego->mozo.bandeja[o].cantidad_platos = juego->mozo.bandeja[o + 1].cantidad_platos;
                        for (int p = 0; p < juego->mozo.bandeja[o + 1].cantidad_platos; p++){
                            juego->mozo.bandeja[o].platos[p] = juego->mozo.bandeja[o + 1].platos[p];
                        }
                    }
                    juego->mozo.cantidad_bandeja--;
                }
            }
        }   
    }
}
//Pre: --
//Post: Cuando se use la "SUPER-ACCION" va a interactuar con los elementos que se encuentre en el camino
void elementos_super_acciones(juego_t * juego, char accion){
    accion_agarrar_moneda(juego);
    accion_agarrar_patin(juego);
    pisar_cucaracha(juego);
    accion_mopa(juego, accion);    
    cocina_preparacion(juego);
    pedidos_bandeja(juego);
    entregar_comida(juego);
    resbalar_charco(juego);  
}
//Pre: --
//Post: Si "juego->mozo.patines_puestos" es true la siguiente accion se ejecuta hasta que este se choque contra una mesa o la pared
void super_accion_arriba(juego_t * juego, char accion){
    if (accion == MOV_ARRIBA && juego->mozo.posicion.fil != 0 && juego->mozo.patines_puestos){
        bool corte = false;
        while (juego->mozo.posicion.fil != 0 && !corte){
            for (int i = 0; i < juego->cantidad_mesas; i++){
                for (int j = 0; j < MAX_CUATRO_MESAS_JUNTAS; j++){
                    if ((juego->mozo.posicion.fil == juego->mesas[i].posicion->fil + 1 && juego->mozo.posicion.col == juego->mesas[i].posicion->col) || (juego->mozo.posicion.fil == juego->mesas[i].posicion[j].fil + 1 && juego->mozo.posicion.col == juego->mesas[i].posicion[j].col)){
                        juego->mozo.posicion.fil++;
                        corte = true;
                    }
                }
            }
            elementos_super_acciones(juego, accion);     
            juego->mozo.posicion.fil--;
        }         
        juego->mozo.patines_puestos = false;
        juego->movimientos++;
        juego->mozo.cantidad_patines--;
        bajar_paciencia_mov(juego);
        platos_preparandose(juego);
    }
}
//Pre: --
//Post: Si "juego->mozo.patines_puestos" es true la siguiente accion se ejecuta hasta que este se choque contra una mesa o la pared
void super_accion_abajo(juego_t * juego, char accion){
    if (accion == MOV_ABAJO && juego->mozo.posicion.fil != MAX_FILAS - 1 && juego->mozo.patines_puestos){
        bool corte = false;
        while (juego->mozo.posicion.fil != MAX_FILAS - 1 && !corte){
            for (int i = 0; i < juego->cantidad_mesas; i++){
                for (int j = 0; j < MAX_CUATRO_MESAS_JUNTAS; j++){
                    if ((juego->mozo.posicion.fil == juego->mesas[i].posicion->fil - 1 && juego->mozo.posicion.col == juego->mesas[i].posicion->col) || (juego->mozo.posicion.fil == juego->mesas[i].posicion[j].fil - 1 && juego->mozo.posicion.col == juego->mesas[i].posicion[j].col)){
                        juego->mozo.posicion.fil--;
                        corte = true;
                    }
                }
            }
            elementos_super_acciones(juego, accion); 
            juego->mozo.posicion.fil++;
        }         
        juego->mozo.patines_puestos = false;
        juego->movimientos++;
        juego->mozo.cantidad_patines--;
        bajar_paciencia_mov(juego);
        platos_preparandose(juego);
    }
}
//Pre: --
//Post: Si "juego->mozo.patines_puestos" es true la siguiente accion se ejecuta hasta que este se choque contra una mesa o la pared
void super_accion_derecha(juego_t * juego, char accion){
    if (accion == MOV_DERECHA && juego->mozo.posicion.col != MAX_COLUMNAS - 1 && juego->mozo.patines_puestos){
        bool corte = false;
        while (juego->mozo.posicion.col != MAX_COLUMNAS - 1 && !corte){
            for (int i = 0; i < juego->cantidad_mesas; i++){
                for (int j = 0; j < MAX_CUATRO_MESAS_JUNTAS; j++){
                    if ((juego->mozo.posicion.fil == juego->mesas[i].posicion->fil && juego->mozo.posicion.col == juego->mesas[i].posicion->col - 1) || (juego->mozo.posicion.fil == juego->mesas[i].posicion[j].fil && juego->mozo.posicion.col == juego->mesas[i].posicion[j].col - 1)){
                        juego->mozo.posicion.col--;
                        corte = true;
                    }
                }
            }          
            elementos_super_acciones(juego, accion); 
            juego->mozo.posicion.col++;
        }         
        juego->mozo.patines_puestos = false;
        juego->movimientos++;
        juego->mozo.cantidad_patines--;
        bajar_paciencia_mov(juego);
        platos_preparandose(juego);
    }
}
//Pre: --
//Post: Si "juego->mozo.patines_puestos" es true la siguiente accion se ejecuta hasta que este se choque contra una mesa o la pared
void super_accion_izquierda(juego_t * juego, char accion){
    if (accion == MOV_IZQUIERDA && juego->mozo.posicion.col != 0 && juego->mozo.patines_puestos){
        bool corte = false;
        while (juego->mozo.posicion.col != 0 && !corte){
            for (int i = 0; i < juego->cantidad_mesas; i++){
                for (int j = 0; j < MAX_CUATRO_MESAS_JUNTAS; j++){
                    if ((juego->mozo.posicion.fil == juego->mesas[i].posicion->fil && juego->mozo.posicion.col == juego->mesas[i].posicion->col + 1) || (juego->mozo.posicion.fil == juego->mesas[i].posicion[j].fil && juego->mozo.posicion.col == juego->mesas[i].posicion[j].col + 1)){
                        juego->mozo.posicion.col++;
                        corte = true;
                    }
                }
            }                        
            elementos_super_acciones(juego, accion); 
            juego->mozo.posicion.col--;
        }         
        juego->mozo.patines_puestos = false;
        juego->movimientos++;
        juego->mozo.cantidad_patines--;
        bajar_paciencia_mov(juego);
        platos_preparandose(juego);
    }
}
//Pre: --
//Post: Imprime por pantalla la matris completa con sus repectivos elementos
void mostrar_elemento_matris(char restaurante[MAX_FILAS][MAX_COLUMNAS]){
    for (int i = 0; i < MAX_FILAS; i++){
        printf("\n|");
        for (int j = 0; j < MAX_COLUMNAS; j++){
            printf(" %c |", restaurante[i][j]);
        }
        printf("\n");
    }
}
//Pre: --
//Post: Imprime por pantalla toda la informacion sobre si el jugador tiene la mopa
void mostrar_info_mopa(juego_t juego){
    if (juego.mozo.tiene_mopa == true){
        printf("Tengo la mopa \n");
    }else if (juego.mozo.tiene_mopa == false){
        printf("No tengo la mopa \n");
    }    

}
//Pre: --
//Post: Muestra un mensaje para que el jugador sepa si gano o perdio
void msj_teminado(juego_t juego){
    if (juego.movimientos == MAX_MOVIMIENTOS && juego.dinero >= MAX_DINERO){
        printf("GANASTE");
    }else if (juego.movimientos == MAX_MOVIMIENTOS && juego.dinero < MAX_DINERO){
        printf("PERDISTE");
    }
}
//Pre: --
//Post: Imprime por pantalla toda la informacion nescesaria para el jugador sobre su personaje
void mostrar_info_jugador(juego_t juego){
    printf("Movimientos: %i \n", juego.movimientos);
    printf("Dinero: %i \n", juego.dinero);
    printf("Pedidos %i\n", juego.mozo.cantidad_pedidos);
    mostrar_info_mopa(juego);
    printf("Patines: %i \n", juego.mozo.cantidad_patines);
    for (int i = 0; i < juego.cocina.cantidad_preparacion; i++){
        printf("Preparando: mesa %i en %i \n", juego.cocina.platos_preparacion[i].id_mesa, juego.cocina.platos_preparacion[i].tiempo_preparacion);
    }
    for (int i = 0; i < juego.cocina.cantidad_listos; i++){
        printf("Listo: mesa %i \n", juego.cocina.platos_listos[i].id_mesa);
    }
    for (int i = 0; i < juego.mozo.cantidad_bandeja; i++){
        printf("Bandeja: mesa %i \n", juego.mozo.bandeja[i].id_mesa);
    }
    if (juego.mozo.patines_puestos){
        printf("SUPER-ACCION ACTIVADA (%c,%c,%c,%c)\n", MOV_ARRIBA, MOV_IZQUIERDA, MOV_ABAJO, MOV_DERECHA);
    }else{
        printf("Ingrese una opcion (%c,%c,%c,%c), Agarrar mopa = '%c', Tomar pedido = '%c', Usar patines = '%c'\n", MOV_ARRIBA, MOV_IZQUIERDA, MOV_ABAJO, MOV_DERECHA, TIPO_MOPA, TIPO_PEDIDO, TIPO_PATINES);
    }
    
}
void inicializar_juego(juego_t *juego){ 
    char restaurante [MAX_FILAS][MAX_COLUMNAS];
    celdas_vacias(restaurante);
    inicializar_juego_general(juego, restaurante);
    inicializar_mesas(juego, restaurante);
    inicializar_cocina(juego, restaurante);
    inicializar_mozo(juego, restaurante);
    inicializar_pedidos_mozo(juego, restaurante);
    inicializar_bandeja_mozo(juego, restaurante);
    inicializar_herramientas(juego, restaurante);
    inicializar_obstaculos(juego, restaurante);
}
void realizar_jugada(juego_t *juego , char accion){
    accion_arriba(juego, accion);
    accion_abajo(juego, accion);
    accion_derecha(juego, accion);
    accion_izquierda(juego, accion);
    accion_mopa(juego, accion);
    accion_agarrar_moneda(juego);
    accion_agarrar_patin(juego);
    accion_patin(juego, accion);
    llegada_de_comesales(juego);
    aparicion_cucarachas(juego, accion);
    resbalar_charco(juego);
    pisar_cucaracha(juego);
    paciencia_agotada(juego);
    accion_pedidos(juego, accion);
    cocina_preparacion(juego);
    cocina_finalizado(juego);
    pedidos_bandeja(juego);
    entregar_comida(juego);
    super_accion_arriba(juego, accion);
    super_accion_abajo(juego, accion);
    super_accion_derecha(juego, accion);
    super_accion_izquierda(juego, accion);
}
void mostrar_juego(juego_t juego){
    char restaurante [MAX_FILAS][MAX_COLUMNAS];
    celdas_vacias(restaurante);
    asignar_espacio_mesas_juntas(juego, restaurante);
    asignar_espacio_herramientas(juego, restaurante);
    asignar_espacio_obstaculos(juego, restaurante);
    asignar_espacio(restaurante, juego.cocina.posicion.col, juego.cocina.posicion.fil, TIPO_COCINA);
    asignar_espacio(restaurante, juego.mozo.posicion.col, juego.mozo.posicion.fil, TIPO_MOZO);
    mostrar_elemento_matris(restaurante);
    mostrar_info_jugador(juego);
    msj_teminado(juego);
}
int estado_juego(juego_t juego){
    if (juego.movimientos == MAX_MOVIMIENTOS && juego.dinero >= MAX_DINERO){
        return 1;
    }else if (juego.movimientos == MAX_MOVIMIENTOS && juego.dinero < MAX_DINERO){
        return -1;
    }else{
        return 0;
    }
}
void destruir_juego(juego_t *juego){
    free(juego->cocina.platos_preparacion);
    free(juego->cocina.platos_listos);
}

    