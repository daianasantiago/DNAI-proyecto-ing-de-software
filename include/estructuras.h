// estructuras.h
// Aqui estan las constantes, las estructuras y las variables globales
// que usan los demas archivos. 
#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

#include <time.h>   // time_t, para guardar fecha y hora 

#define MAX_PRODUCTOS 100        // maximo de productos en el catalogo 
#define MAX_MOVIMIENTOS 1000     // maximo de registros en el historial 
#define CLAVE_PROPIETARIO "1234" // clave de prueba 

// Datos de un producto 
typedef struct {
    char codigo[15];            // codigo unico, por ejemplo LCH01 
    char nombre[50];
    int cantidad_disponible;    // unidades que hay ahorita 
    int stock_minimo;           // si llega a este numero se manda alerta 
} Producto;

// Datos de un movimiento (entrada, salida o correccion) 
typedef struct {
    int id_movimiento;          // 1, 2, 3... 
    char codigo_producto[15];
    int tipo;                   // 1 = entrada, 0 = salida, 2 = correccion 
    int cantidad;
    char empleado[40];          // quien lo registro 
    time_t fecha_hora;

    // Estos campos solo se usan en las correcciones 
    int cantidad_anterior;      // cantidad que habia antes de corregir 
    int id_original;            // ID del movimiento que se corrige 
    int tipo_original;          // si el original era entrada o salida 
    char motivo[100];
    char autorizador[40];
} Movimiento;

// Variables globales. "extern" significa que se crean en main.c 
extern Producto catalogo[MAX_PRODUCTOS];
extern Movimiento historial[MAX_MOVIMIENTOS];
extern int totalProductos;
extern int totalMovimientos;

extern char nombreUsuario[40];
extern int rolActual;                  // 1 Propietario, 2 Empleado, 3 Compras 
extern char mensajeError[200];         // ultimo error que ocurrio 

// Datos que necesita registrarCorreccion() 
extern int idMovimientoCorregir;
extern char motivoCorreccion[100];
extern char empleadoCorreccion[40];
extern char autorizadorCorreccion[40];

#endif
