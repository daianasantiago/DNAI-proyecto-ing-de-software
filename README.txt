SISTEMA DE GESTION DE INVENTARIO - ORGANIZACION MODULAR
Creamos un programa de inventario para una tienda pequeña que reemplace el control manual.
El sistema nos va a permitir identificar cada producto, consultar cuántas
unidades hay disponibles, registrar entradas y salidas con trazabilidad y avisar al propietario
cuándo un producto llegue a su nivel mínimo de existencias. Así el propietario podrá decidir
a tiempo cuándo reabastecer y detectar diferencias en el inventario.

Equipo:
Daiana Santiago 4710372
Nicol Valdez 5355389
Abril Gutierrez 5349876
Isabel Meling 5325821

Estructura:
- include/: archivos .h (declaraciones, estructuras y constantes).
- src/: archivos .c (implementacion de funciones).

Compilacion desde la carpeta SistemaInventario: // Al momento de pegar esto en la termina, se va a hacer el .exe en la carpeta "SistemaInventario"

    gcc -std=c99 -Wall -Wextra -Iinclude src/main.c src/interfaz.c src/catalogo.c src/movimientos.c src/reportes.c -o inventario

Ejecucion:
    ./inventario

En Windows (MinGW):
    inventario.exe

La clave de prueba del propietario es: 1234

NOTAS:
- Los datos se mantienen en memoria y se pierden al cerrar el programa.
- Los productos y movimientos iniciales son datos de ejemplo cargados en main.c.

Notas de la version 1.02:
- Agruegue mas comentiarios en las funciones para que fuera mas facil de comprender
- "Simplifique" (con ayuda de mi hermano lol) entre varias comillas (muchas) las funciones, deberian de funcionar igual
- Todas las funciones mantienen su nombre para que sea mas facil encontrarlas en los includes

Notas: la versiones van de el nombre del archivo - nombre del archivo.1 - nombre del archivo.2 - nombre del archivo.3
