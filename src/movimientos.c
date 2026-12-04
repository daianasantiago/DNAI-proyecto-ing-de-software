// movimientos.c
// Entradas, salidas, correcciones e historial. 
#include <stdio.h>    //sprintf : crea un texto con formato y lo guarda dentro de un arreglo de caracteres en lugar de imprimirlo en la consola
#include <string.h>   
#include "../include/movimientos.h"
#include "../include/catalogo.h"

// guardarHistorial: agrega un registro al final del historial.
// No cambia el stock, solo guarda los datos con la fecha y hora actual.
// Regresa 1 si se guardo, o 0 si el historial esta lleno. 
int guardarHistorial(const char *codigo, int tipo, int cantidad, const char *empleado,
                     int cantidad_anterior, int id_original, int tipo_original,
                     const char *motivo, const char *autorizador) {
    Movimiento *m;

    if (totalMovimientos >= MAX_MOVIMIENTOS) {
        strcpy(mensajeError, "El historial de movimientos esta lleno.");
        return 0;
    }

    m = &historial[totalMovimientos];   // siguiente espacio libre 
    m->id_movimiento = totalMovimientos + 1;
    strcpy(m->codigo_producto, codigo);
    m->tipo = tipo;
    m->cantidad = cantidad;
    strcpy(m->empleado, empleado);
    m->fecha_hora = time(NULL);
    m->cantidad_anterior = cantidad_anterior;
    m->id_original = id_original;
    m->tipo_original = tipo_original;
    strcpy(m->motivo, motivo);
    strcpy(m->autorizador, autorizador);
    totalMovimientos++;
    return 1;
}

// registrarMovimiento hace una entrada (tipo 1) o una salida (tipo 0).
// Revisa los datos, cambia el stock y lo anota en el historial.
// Regresa 1 si se pudo, o 0 si hubo un error. */
int registrarMovimiento(const char *codigo, int tipo, int cantidad, const char *empleado) {
    Producto *p = buscarProducto(catalogo, codigo);

    if (cantidad <= 0) {
        strcpy(mensajeError, "La cantidad debe ser un numero entero mayor a cero.");
        return 0;
    }
    if (empleado == NULL || empleado[0] == '\0') {
        strcpy(mensajeError, "Debe indicarse el empleado responsable.");
        return 0;
    }
    if (p == NULL) {
        strcpy(mensajeError, "Producto no encontrado en el catalogo.");
        return 0;
    }
    if (tipo != 0 && tipo != 1) {
        strcpy(mensajeError, "Tipo de movimiento no valido.");
        return 0;
    }
    // Importante: no se puede sacar mas de lo que hay (no hay negativos) 
    if (tipo == 0 && cantidad > p->cantidad_disponible) {
        sprintf(mensajeError, "No hay suficientes existencias de '%s' (disponibles: %d).",
                p->nombre, p->cantidad_disponible);
        return 0;
    }
    // Se revisa antes de cambiar el stock, para no cambiarlo sin registro
    if (totalMovimientos >= MAX_MOVIMIENTOS) {
        strcpy(mensajeError, "El historial de movimientos esta lleno.");
        return 0;
    }

    if (tipo == 1) {
        p->cantidad_disponible += cantidad;
    } else {
        p->cantidad_disponible -= cantidad;
    }

    // Ya revisamos que hay espacio, asi que se puede guardar 
    return guardarHistorial(p->codigo, tipo, cantidad, empleado, 0, 0, tipo, "", "");
}

// registrarCorreccion: corrige la cantidad de un movimiento anterior.
// El movimiento original NO se borra, se agrega un registro nuevo (tipo 2).
// Usa las variables globales idMovimientoCorregir, motivoCorreccion, empleadoCorreccion y autorizadorCorreccion.
// Regresa 1 si se pudo, o 0 si hubo un error. 
int registrarCorreccion(Producto productos[], int total_productos, int nueva_cantidad) {
    int i;
    int pos = -1;       // posicion del movimiento original 
    int vigente;        // cantidad que vale actualmente 
    int diferencia;
    int nuevoStock;
    Producto *p = NULL;

    // 1. Buscar el movimiento original 
    for (i = 0; i < totalMovimientos; i++) {
        if (historial[i].id_movimiento == idMovimientoCorregir) {
            pos = i;
        }
    }
    if (pos < 0) {
        strcpy(mensajeError, "El ID del movimiento no existe.");
        return 0;
    }
    if (historial[pos].tipo == 2) {
        strcpy(mensajeError, "Ese registro ya es una correccion; corrija el movimiento original.");
        return 0;
    }
    if (nueva_cantidad < 0) {
        strcpy(mensajeError, "La cantidad corregida no puede ser negativa.");
        return 0;
    }

    // 2. Buscar el producto de ese movimiento 
    for (i = 0; i < total_productos; i++) {
        if (strcmp(productos[i].codigo, historial[pos].codigo_producto) == 0) {
            p = &productos[i];
            break;
        }
    }
    if (p == NULL) {
        strcpy(mensajeError, "El producto del movimiento no existe en el catalogo.");
        return 0;
    }

    // 3. Si ya se habia corregido antes, vale la ultima correccion 
    vigente = historial[pos].cantidad;
    for (i = 0; i < totalMovimientos; i++) {
        if (historial[i].tipo == 2 && historial[i].id_original == idMovimientoCorregir) {
            vigente = historial[i].cantidad;
        }
    }
    diferencia = nueva_cantidad - vigente;
    if (diferencia == 0) {
        strcpy(mensajeError, "La cantidad corregida es igual a la actual.");
        return 0;
    }

    // 4. Calcular el stock: en entradas se suma la diferencia y en salidas se resta 
    if (historial[pos].tipo == 1) {
        nuevoStock = p->cantidad_disponible + diferencia;
    } else {
        nuevoStock = p->cantidad_disponible - diferencia;
    }
    if (nuevoStock < 0) {
        strcpy(mensajeError, "La correccion dejaria el inventario en negativo.");
        return 0;
    }

    // 5. Guardar la correccion y despues actualizar el stock 
    if (guardarHistorial(p->codigo, 2, nueva_cantidad, empleadoCorreccion,
                         vigente, idMovimientoCorregir, historial[pos].tipo,
                         motivoCorreccion, autorizadorCorreccion) == 0) {
        return 0;
    }
    p->cantidad_disponible = nuevoStock;
    return 1;
}
