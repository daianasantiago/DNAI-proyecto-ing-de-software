/*Este es el programa principal, cada funcion esta dentro de las librearias establecidas y se ejecutan dentro del main*/
//Equipo:
//Daiana Santiago 4710372
//Nicol Valdez 5355389
//Abril Gutierrez 5349876
//Isabel Meling 5325821

// main.c
// Aqui empieza el programa: carga datos de ejemplo, pide el rol y muestra el menu principal. 
#include <stdio.h>    
#include <string.h>   
#include "../include/estructuras.h"
#include "../include/interfaz.h"
#include "../include/catalogo.h"
#include "../include/movimientos.h"

// Variables globales (se crean solo en el main) 
Producto catalogo[MAX_PRODUCTOS];
Movimiento historial[MAX_MOVIMIENTOS];
int totalProductos = 0;
int totalMovimientos = 0;

char nombreUsuario[40] = "";
int rolActual = 0;
char mensajeError[200] = "";
int idMovimientoCorregir = 0;
char motivoCorreccion[100] = "";
char empleadoCorreccion[40] = "";
char autorizadorCorreccion[40] = "";

int main(void) {
    int opcion;
    int intentos = 0;
    int claveCorrecta = 0;
    char clave[40];

    // 1. Productos de ejemplo: codigo, nombre, stock inicial, stock minimo 
    registrarProducto(catalogo, "LCH01", "Leche Entera 1L", 15, 5);
    registrarProducto(catalogo, "LCH02", "Leche Deslactosada 1L", 8, 5);
    registrarProducto(catalogo, "REF01", "Refresco 600ml", 8, 4);
    registrarProducto(catalogo, "ACE01", "Aceite 1L", 3, 3);
    registrarProducto(catalogo, "HAR01", "Harina de Trigo 1kg", 4, 10);
    registrarProducto(catalogo, "SAL01", "Sal Fina 1kg", 20, 5);
    registrarProducto(catalogo, "ARR01", "Arroz 1kg", 30, 8);

    // Dos salidas de ejemplo para que el reporte tenga datos 
    //guardarHistorial("HAR01", 0, 20, "Isabel Meling", 0, 0, 0, "", "");
    //guardarHistorial("LCH01", 0, 14, "Isabel Meling", 0, 0, 0, "", "");

    // Les ponemos fecha de hace 1 y 2 dias (86400 segundos = 1 dia) 
    historial[0].fecha_hora = time(NULL) - 86400;
    historial[1].fecha_hora = time(NULL) - 2 * 86400;

    // 2. Inicio de sesion 
    printf("===========================================================\n");
    printf("INICIO DE SESION\n");
    printf("[1] Propietario\n[2] Empleado de tienda\n[3] Responsable de Compras\n");

    while (rolActual < 1 || rolActual > 3) {
        rolActual = leerNumero("Seleccione su rol: ");
    }

    // Solo el propietario necesita clave y tiene 3 intentos 
    if (rolActual == 1) {
        while (intentos < 3 && claveCorrecta == 0) {
            leerTexto("Clave del Propietario: ", clave, sizeof(clave));
            if (strcmp(clave, CLAVE_PROPIETARIO) == 0) {
                claveCorrecta = 1;
            } else {
                intentos++;
                printf("Clave incorrecta. Intentos restantes: %d\n", 3 - intentos);
            }
        }
        if (claveCorrecta == 0) {
            printf("Demasiados intentos fallidos. Saliendo del sistema.\n");
            return 0;
        }
    }

    // No se deja el nombre vacio porque se guarda en cada movimiento 
    while (nombreUsuario[0] == '\0') {
        leerTexto("Ingrese su nombre o ID de empleado: ", nombreUsuario, sizeof(nombreUsuario));
    }

    // 3. Menu principal: se repite hasta que se elige 0 
    do {
        opcion = mostrarMenuPrincipal(rolActual);
        switch (opcion) {
            case 1: menuMovimiento(1); break;   //entrada 
            case 2: menuMovimiento(0); break;   // salida 
            case 3: menuConsulta(); break;
            case 4: menuReportes(); break;
            case 5: menuCorrecciones(); break;
        }
    } while (opcion != 0);

    printf("\nSaliendo del sistema. Hasta luego, %s!\n", nombreUsuario);
    return 0;
}
