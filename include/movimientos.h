// movimientos.h
//Funcoines para entradas, salidas, correcciones e historial. 
#ifndef MOVIMIENTOS_H
#define MOVIMIENTOS_H

#include "estructuras.h"

int registrarMovimiento(const char *codigo, int tipo, int cantidad, const char *empleado);
int registrarCorreccion(Producto catalogo[], int total_productos, int nueva_cantidad);
int guardarHistorial(const char *codigo, int tipo, int cantidad, const char *empleado,
                     int cantidad_anterior, int id_original, int tipo_original,
                     const char *motivo, const char *autorizador);

#endif
