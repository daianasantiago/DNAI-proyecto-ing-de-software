// catalogo.h
// Funciones para dar de alta y buscar productos. 
#ifndef CATALOGO_H
#define CATALOGO_H

#include "estructuras.h"

int registrarProducto(Producto catalogo[], const char *codigo, const char *nombre,
                      int stock_inicial, int stock_minimo);
Producto *buscarProducto(Producto catalogo[], const char *codigo);

#endif
