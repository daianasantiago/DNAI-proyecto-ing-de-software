//catalogo.c
// Alta y busqueda de productos. 
#include <string.h>   
#include "../include/catalogo.h"

// registrarProducto: agrega un producto nuevo al catalogo.
// Regresa 1 si se guardo, o 0 si hubo un error (queda en mensajeError).
int registrarProducto(Producto productos[], const char *codigo, const char *nombre,
                      int stock_inicial, int stock_minimo) {
    // Validaciones antes de guardar 
    if (totalProductos >= MAX_PRODUCTOS) {
        strcpy(mensajeError, "El catalogo esta lleno.");
        return 0;
    }
    if (codigo == NULL || nombre == NULL || codigo[0] == '\0' || nombre[0] == '\0') {
        strcpy(mensajeError, "El codigo y el nombre no pueden estar vacios.");
        return 0;
    }
    if (stock_inicial < 0 || stock_minimo < 0) {
        strcpy(mensajeError, "El stock inicial y el minimo no pueden ser negativos.");
        return 0;
    }
    if (buscarProducto(productos, codigo) != NULL) {
        strcpy(mensajeError, "Ya existe un producto con ese codigo.");
        return 0;
    }

    // Se guarda en la siguiente posicion libre del arreglo 
    strcpy(productos[totalProductos].codigo, codigo);
    strcpy(productos[totalProductos].nombre, nombre);
    productos[totalProductos].cantidad_disponible = stock_inicial;
    productos[totalProductos].stock_minimo = stock_minimo;
    totalProductos++;
    return 1;
}

//buscarProducto: busca un producto por su codigo exacto.
// Regresa un apuntador al producto, o NULL si no existe. 
Producto *buscarProducto(Producto productos[], const char *codigo) {
    int i;
    for (i = 0; i < totalProductos; i++) {
        if (strcmp(productos[i].codigo, codigo) == 0) {
            return &productos[i];
        }
    }
    return NULL;
}
