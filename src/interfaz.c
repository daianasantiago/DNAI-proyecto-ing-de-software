// interfaz.c
// Todo lo que se ve en pantalla: menus, lectura de datos y mensajes.
#include <stdio.h>    // sscanf: lee datos desde la entrada estándar y los convierte según un formato indicado y los guarda en variables
#include <string.h>   // strstr: busca la primera aparición de una subcadena dentro de otra cadena y devuelve un puntero a su inicio
#include <stdlib.h>   // atoi: convierte una cadena de caracteres en un número entero base 10        exit: termina de inmediato todo el programa y devuelve un código de estado entero al sistema operativo o al proceso que lo llamó
#include <ctype.h>    // tolower: Convierte todas las mayusculas a minuscalas para poder comparar o buscar el arreglo
#include <time.h>     /* localtime, strftime */
#include "../include/interfaz.h"
#include "../include/catalogo.h"
#include "../include/movimientos.h"
#include "../include/reportes.h"

// -Lectura de datos 
// leerTexto: muestra un mensaje y guarda lo que escribe el usuario, tam es el tamano del arreglo destino. 
void leerTexto(const char *prompt, char *destino, int tam) {
    printf("%s", prompt);
    if (fgets(destino, tam, stdin) == NULL) {
        printf("\n");
        exit(0);   // ya no hay entrada, se cierra el programa 
    }
    destino[strcspn(destino, "\n")] = '\0';   // quita el Enter 
}

// leerNumero: lee un numero entero. Regresa -1 si se escribio otra cosa. 
int leerNumero(const char *prompt) {
    char buffer[50];
    char extra;   // sirve para detectar cosas como "5abc" que no es solamente numeros como es necesario
    int n;

    leerTexto(prompt, buffer, sizeof(buffer));
    if (sscanf(buffer, " %d %c", &n, &extra) != 1) {
        return -1;
    }
    return n;
}

// aMinusculas: convierte un texto a minusculas, para que al buscar no importen las mayusculas. 
void aMinusculas(char *texto) {
    int i;
    for (i = 0; texto[i] != '\0'; i++) {
        texto[i] = (char)tolower((unsigned char)texto[i]);
    }
}

// -Mensajes 

// mostrarMensajeError: muestra el error y espera un Enter.
void mostrarMensajeError(const char *mensaje) {
    char pausa[10];
    printf("\n[ERROR]: %s\n", mensaje);
    leerTexto("Presione Enter para continuar...", pausa, sizeof(pausa));
}

// mostrarMensajeExito: avisa que todo salio bien y espera un Enter. 
void mostrarMensajeExito(const char *mensaje) {
    char pausa[10];
    printf("\n[EXITO]: %s\n", mensaje);
    leerTexto("Presione Enter para continuar...", pausa, sizeof(pausa));
}

// mostrarAlerta: muestra el aviso de stock bajo de un producto. 
void mostrarAlerta(const Producto *p) {
    printf("\n[ALERTA DE INVENTARIO BAJO]\n");
    printf("Producto: %s (Cod: %s)\nStock actual: %d\nMinimo: %d\n",
           p->nombre, p->codigo, p->cantidad_disponible, p->stock_minimo);
}

// -Menus 

// mostrarMenuPrincipal: muestra las opciones segun el rol y regresa la opcion elegida. Vuelve a preguntar si no es valida.
// Roles: 1 Propietario, 2 Empleado, 3 Responsable de Compras. 
int mostrarMenuPrincipal(int rol) {
    int opcion;
    int valida = 0;

    while (valida == 0) {
        printf("\n===========================================================\n");
        printf("SISTEMA DE GESTION DE INVENTARIO\nUsuario: %s\n", nombreUsuario);
        if (rol == 1 || rol == 2) {
            printf("[1] Registrar Entrada\n[2] Registrar Salida\n");
            printf("[5] Correcciones e Historial\n");
        }
        printf("[3] Consulta de Existencias y Catalogo\n");
        if (rol == 1 || rol == 3) {
            printf("[4] Reportes y Alertas\n");
        }
        printf("[0] Salir\n");
        opcion = leerNumero("Seleccione una opcion: ");

        // Revisar que la opcion si le toque a ese rol 
        if (opcion == 0 || opcion == 3) {
            valida = 1;
        } else if ((opcion == 1 || opcion == 2 || opcion == 5) && (rol == 1 || rol == 2)) {
            valida = 1;
        } else if (opcion == 4 && (rol == 1 || rol == 3)) {
            valida = 1;
        } else {
            printf("Opcion no valida para su rol.\n");
        }
    }
    return opcion;
}

// menuMovimiento: pantalla para registrar una entrada (1) o salida (0).
// Busca el producto, pide la cantidad y muestra el resumen. 
void menuMovimiento(int tipo) {
    char texto[80];        // lo que escribe el usuario 
    char textoMin[80];     // lo mismo pero en minusculas 
    char nombreMin[50];
    char fecha[30];
    int i;
    int n = 0;             // cuantos productos coinciden 
    int op, cantidad, antes;
    int encontrados[MAX_PRODUCTOS];   // posiciones de los que coinciden 
    Producto *p;

    if (tipo == 1) {
        printf("\n--- REGISTRAR ENTRADA ---\n");
    } else {
        printf("\n--- REGISTRAR SALIDA ---\n");
    }

    // 1. Buscar por parte del nombre o por codigo exacto 
    leerTexto("Ingrese nombre o codigo del producto: ", texto, sizeof(texto));
    strcpy(textoMin, texto);
    aMinusculas(textoMin);

    for (i = 0; i < totalProductos; i++) {
        strcpy(nombreMin, catalogo[i].nombre);
        aMinusculas(nombreMin);
        if (textoMin[0] != '\0' &&
            (strstr(nombreMin, textoMin) != NULL || strcmp(catalogo[i].codigo, texto) == 0)) {
            encontrados[n] = i;
            n++;
        }
    }
    if (n == 0) {
        mostrarMensajeError("No se encontro ningun producto.");
        return;
    }

    // 2. El usuario escoge de la lista 
    for (i = 0; i < n; i++) {
        p = &catalogo[encontrados[i]];
        printf("[%d] %s | %s | Stock: %d\n", i + 1, p->codigo, p->nombre, p->cantidad_disponible);
    }
    op = leerNumero("Seleccione producto (0 cancela): ");
    if (op < 1 || op > n) {
        return;
    }
    p = &catalogo[encontrados[op - 1]];

    // 3. Registrar el movimiento 
    cantidad = leerNumero("Ingrese la cantidad: ");
    antes = p->cantidad_disponible;
    if (registrarMovimiento(p->codigo, tipo, cantidad, nombreUsuario) == 0) {
        mostrarMensajeError(mensajeError);
        return;
    }

    // 4. Mostrar el resumen 
    strftime(fecha, sizeof(fecha), "%d/%m/%Y %H:%M:%S",
             localtime(&historial[totalMovimientos - 1].fecha_hora));
    printf("\nMovimiento MOV-%04d registrado.\n", totalMovimientos);
    printf("Producto: %s | Tipo: ", p->nombre);
    if (tipo == 1) {
        printf("Entrada");
    } else {
        printf("Salida");
    }
    printf(" | Cantidad: %d\n", cantidad);
    printf("Stock anterior: %d | Stock actual: %d\n", antes, p->cantidad_disponible);
    printf("Empleado: %s | Fecha: %s\n", nombreUsuario, fecha);

    if (verificarAlertaStockBajo(p)) {
        mostrarAlerta(p);
    }
    leerTexto("Presione Enter para continuar...", texto, sizeof(texto));
}

// menuConsulta: buscar productos, ver el catalogo y (solo propietario) registrar productos nuevos. 
void menuConsulta(void) {
    int op = -1;
    int i, hay, stock, minimo;
    char texto[80];
    char nombreMin[50];
    char codigo[15];
    char nombre[50];
    Producto *p;

    while (op != 0) {
        printf("\n--- CONSULTA Y BUSQUEDA ---\n");
        printf("[1] Buscar por codigo\n[2] Buscar por nombre\n[3] Ver catalogo completo\n");
        if (rolActual == 1) {
            printf("[4] Registrar producto\n");
        }
        printf("[0] Regresar\n");
        op = leerNumero("Seleccione: ");

        if (op == 1) {
            // Busqueda por codigo 
            leerTexto("Codigo: ", texto, sizeof(texto));
            p = buscarProducto(catalogo, texto);
            if (p != NULL) {
                printf("%s | %s | Stock: %d | Minimo: %d\n", p->codigo, p->nombre,
                       p->cantidad_disponible, p->stock_minimo);
            } else {
                mostrarMensajeError("Producto no encontrado.");
            }
        } else if (op == 2) {
            // Busqueda por nombre o parte del nombre 
            leerTexto("Nombre o parte del nombre: ", texto, sizeof(texto));
            aMinusculas(texto);
            hay = 0;
            for (i = 0; i < totalProductos; i++) {
                strcpy(nombreMin, catalogo[i].nombre);
                aMinusculas(nombreMin);
                if (strstr(nombreMin, texto) != NULL) {
                    printf("%s | %s | Stock: %d | Minimo: %d\n", catalogo[i].codigo,
                           catalogo[i].nombre, catalogo[i].cantidad_disponible,
                           catalogo[i].stock_minimo);
                    hay = 1;
                }
            }
            if (hay == 0) {
                mostrarMensajeError("No se encontraron productos.");
            }
        } else if (op == 3) {
            // Catalogo completo 
            printf("\nCATALOGO (%d productos)\n", totalProductos);
            for (i = 0; i < totalProductos; i++) {
                printf("%s | %s | Stock: %d | Minimo: %d\n", catalogo[i].codigo,
                       catalogo[i].nombre, catalogo[i].cantidad_disponible,
                       catalogo[i].stock_minimo);
            }
        } else if (op == 4 && rolActual == 1) {
            // Alta de producto 
            leerTexto("Codigo: ", codigo, sizeof(codigo));
            leerTexto("Nombre: ", nombre, sizeof(nombre));
            stock = leerNumero("Existencias iniciales: ");
            minimo = leerNumero("Stock minimo: ");
            if (registrarProducto(catalogo, codigo, nombre, stock, minimo)) {
                mostrarMensajeExito("Producto registrado.");
            } else {
                mostrarMensajeError(mensajeError);
            }
        } else if (op != 0) {
            printf("Opcion no valida.\n");
        }
    }
}

// menuReportes: alertas, reporte de rotacion y sugerencia de compra.
void menuReportes(void) {
    int op = -1;
    int i, hay;
    int salidas[MAX_PRODUCTOS];

    while (op != 0) {
        printf("\n--- REPORTES Y EXISTENCIAS ---\n");
        printf("[1] Alertas de stock bajo\n[2] Reporte de rotacion\n[3] Sugerencia de reposicion\n[0] Regresar\n");
        op = leerNumero("Seleccione: ");

        if (op == 1) {
            hay = 0;
            for (i = 0; i < totalProductos; i++) {
                if (verificarAlertaStockBajo(&catalogo[i])) {
                    mostrarAlerta(&catalogo[i]);
                    hay = 1;
                }
            }
            if (hay == 0) {
                printf("No hay productos con stock bajo.\n");
            }
        } else if (op == 2) {
            generarReporteRotacion(catalogo, totalProductos, salidas);
        } else if (op == 3) {
            generarSugerenciaReposicion(catalogo, totalProductos);
        } else if (op != 0) {
            printf("Opcion no valida.\n");
        }
    }
}

// menuCorrecciones: buscar un movimiento, corregir su cantidad y ver el historial. 
void menuCorrecciones(void) {
    int op = -1;
    int i, id, nueva, pos;
    char texto[50];
    char clave[40];
    char fecha[30];
    char pausa[10];

    while (op != 0) {
        printf("\n--- CORRECCIONES E HISTORIAL ---\n");
        printf("[1] Buscar movimiento por ID\n[2] Corregir cantidad\n[3] Ver historial\n[0] Regresar\n");
        op = leerNumero("Seleccione: ");

        // Las opciones 1 y 2 empiezan buscando el movimiento 
        if (op == 1 || op == 2) {
            leerTexto("ID del movimiento (numero): ", texto, sizeof(texto));
            // Se acepta "3" o "MOV-0003" 
            if (strncmp(texto, "MOV-", 4) == 0) {
                id = atoi(texto + 4);
            } else {
                id = atoi(texto);
            }

            pos = -1;
            for (i = 0; i < totalMovimientos; i++) {
                if (historial[i].id_movimiento == id) {
                    pos = i;
                    break;
                }
            }
            if (pos < 0) {
                mostrarMensajeError("Movimiento no encontrado.");
                continue;   // regresa al menu de correcciones 
            }

            strftime(fecha, sizeof(fecha), "%d/%m/%Y %H:%M:%S",
                     localtime(&historial[pos].fecha_hora));
            printf("MOV-%04d | %s | Tipo: %d | Producto: %s | Cantidad: %d | Empleado: %s\n",
                   id, fecha, historial[pos].tipo, historial[pos].codigo_producto,
                   historial[pos].cantidad, historial[pos].empleado);
        }

        if (op == 2) {
            nueva = leerNumero("Nueva cantidad correcta: ");
            leerTexto("Motivo de la correccion: ", motivoCorreccion, sizeof(motivoCorreccion));
            if (motivoCorreccion[0] == '\0') {
                mostrarMensajeError("Debe indicar el motivo.");
                continue;
            }

            // Si no es el propietario, se pide su clave para autorizar 
            if (rolActual != 1) {
                leerTexto("Clave de autorizacion del Propietario: ", clave, sizeof(clave));
                if (strcmp(clave, CLAVE_PROPIETARIO) != 0) {
                    mostrarMensajeError("Clave incorrecta.");
                    continue;
                }
            }
            strcpy(autorizadorCorreccion, "Propietario");
            idMovimientoCorregir = id;
            strcpy(empleadoCorreccion, nombreUsuario);

            if (registrarCorreccion(catalogo, totalProductos, nueva)) {
                mostrarMensajeExito("Correccion guardada; el movimiento original se conserva.");
            } else {
                mostrarMensajeError(mensajeError);
            }
        } else if (op == 3) {
            printf("\nHISTORIAL (%d registros)\n", totalMovimientos);
            for (i = 0; i < totalMovimientos; i++) {
                strftime(fecha, sizeof(fecha), "%d/%m/%Y %H:%M:%S",
                         localtime(&historial[i].fecha_hora));
                if (historial[i].tipo == 2) {
                    printf("MOV-%04d | %s | Correccion de MOV-%04d (%d -> %d) | %s | Motivo: %s | Autorizo: %s\n",
                           historial[i].id_movimiento, fecha, historial[i].id_original,
                           historial[i].cantidad_anterior, historial[i].cantidad,
                           historial[i].codigo_producto, historial[i].motivo,
                           historial[i].autorizador);
                } else {
                    printf("MOV-%04d | %s | ", historial[i].id_movimiento, fecha);
                    if (historial[i].tipo == 1) {
                        printf("Entrada");
                    } else {
                        printf("Salida");
                    }
                    printf(" | %s | Cant: %d | Emp: %s\n", historial[i].codigo_producto,
                           historial[i].cantidad, historial[i].empleado);
                }
            }
            leerTexto("Presione Enter para continuar...", pausa, sizeof(pausa));
        } else if (op != 0 && op != 1) {
            printf("Opcion no valida.\n");
        }
    }
}
