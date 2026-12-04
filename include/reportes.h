// reportes.h
// Funciones de alertas y reportes. 
#ifndef REPORTES_H
#define REPORTES_H

#include "estructuras.h"

int verificarAlertaStockBajo(const Producto *p);
void generarReporteRotacion(Producto catalogo[], int total_productos, int salidas[]);
void generarSugerenciaReposicion(Producto catalogo[], int total_productos);

#endif
