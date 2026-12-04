//interfaz.h
// Funciones de pantalla: menus, lectura de datos y mensajes.
#ifndef INTERFAZ_H
#define INTERFAZ_H

#include "estructuras.h"

// Lectura de datos
void leerTexto(const char *prompt, char *destino, int tam);
int leerNumero(const char *prompt);
void aMinusculas(char *texto);

// Mensajes en pantalla 
void mostrarMensajeError(const char *mensaje);
void mostrarMensajeExito(const char *mensaje);
void mostrarAlerta(const Producto *p);

// Menus 
int mostrarMenuPrincipal(int rol);
void menuMovimiento(int tipo);
void menuConsulta(void);
void menuReportes(void);
void menuCorrecciones(void);

#endif
