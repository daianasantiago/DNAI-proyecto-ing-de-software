// reportes.c
// Alertas de stock bajo, reporte de rotacion y lista de reposicion. 
#include <stdio.h>    
#include <string.h>   
#include "../include/reportes.h"

// verificarAlertaStockBajo: regresa 1 si el producto esta en su minimo o por debajo, y 0 si todavia hay suficiente. 
int verificarAlertaStockBajo(const Producto *p) {
    if (p != NULL && p->cantidad_disponible <= p->stock_minimo) {
        return 1;
    }
    return 0;
}

// generarReporteRotacion: suma las salidas de los ultimos 7 dias de cada producto, los ordena de mayor a menor y dice si su rotacion es Alta o Baja.
// En salidas[] queda el total de cada producto. 
void generarReporteRotacion(Producto productos[], int total_productos, int salidas[]) {
    int i, j, k, temp;
    int suma = 0;
    int orden[MAX_PRODUCTOS];   // posiciones de los productos ya ordenadas 
    double promedio = 0;
    time_t ahora = time(NULL);

    for (i = 0; i < total_productos; i++) {
        salidas[i] = 0;
        orden[i] = i;
    }

    // 1. Sumar las salidas 
    for (i = 0; i < totalMovimientos; i++) {
        // difftime da segundos; se ignora lo que tenga mas de 7 dias 
        if (difftime(ahora, historial[i].fecha_hora) > 7 * 24 * 3600) {
            continue;
        }
        for (j = 0; j < total_productos; j++) {
            if (strcmp(historial[i].codigo_producto, productos[j].codigo) == 0) {
                if (historial[i].tipo == 0) {
                    salidas[j] += historial[i].cantidad;
                } else if (historial[i].tipo == 2 && historial[i].tipo_original == 0) {
                    // correccion de una salida: se suma solo la diferencia 
                    salidas[j] += historial[i].cantidad - historial[i].cantidad_anterior;
                }
            }
        }
    }

    // 2. Sacar el promedio de salidas 
    for (i = 0; i < total_productos; i++) {
        suma += salidas[i];
    }
    if (total_productos > 0) {
        promedio = (double)suma / total_productos;
    }

    // 3. Ordenar de mayor a menor (metodo burbuja) 
    for (i = 0; i < total_productos - 1; i++) {
        for (j = 0; j < total_productos - 1 - i; j++) {
            if (salidas[orden[j]] < salidas[orden[j + 1]]) {
                temp = orden[j];
                orden[j] = orden[j + 1];
                orden[j + 1] = temp;
            }
        }
    }

    // 4. Imprimir. "Alta" = tuvo salidas y llega al promedio 
    printf("\n====== REPORTE DE ROTACION (ultimos 7 dias) ======\n");
    printf("Codigo | Producto | Salidas semanales | Rotacion\n");
    for (i = 0; i < total_productos; i++) {
        k = orden[i];
        printf("%s | %s | %d unidades | ", productos[k].codigo, productos[k].nombre, salidas[k]);
        if (salidas[k] > 0 && salidas[k] >= promedio) {
            printf("Alta\n");
        } else {
            printf("Baja\n");
        }
    }
}

// generarSugerenciaReposicion: muestra los productos con stock bajo y cuanto se sugiere comprar. Solo informa, no hace ningun pedido. 
void generarSugerenciaReposicion(Producto productos[], int total_productos) {
    int i, sugerido;
    int hay = 0;

    printf("\n=========== LISTA SUGERIDA DE REPOSICION ===========\n");
    printf("Codigo | Producto | Stock actual | Stock minimo | Sugerido\n");
    for (i = 0; i < total_productos; i++) {
        if (verificarAlertaStockBajo(&productos[i])) {
            // La idea es llegar al doble del minimo 
            sugerido = 2 * productos[i].stock_minimo - productos[i].cantidad_disponible;
            if (sugerido < 1) {
                sugerido = 1;
            }
            printf("%s | %s | %d | %d | %d unidades\n",
                   productos[i].codigo, productos[i].nombre,
                   productos[i].cantidad_disponible, productos[i].stock_minimo, sugerido);
            hay = 1;
        }
    }
    if (hay == 0) {
        printf("Ningun producto requiere reposicion por ahora.\n");
    }
    printf("NOTA: lista informativa. No genera un pedido automatico.\n");
}
