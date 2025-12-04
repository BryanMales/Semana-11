#include <stdio.h>
#include "funciones.h"
int main() {
    Libro libros[MAX_LIBROS];
    int contador = 0;
    int opcion;
    do {
        printf("\n---- MENU BIBLIOTECA ----\n");
        printf("1. Registrar un libro\n");
        printf("2. Registrar multiples libros\n");
        printf("3. Mostrar libros\n");
        printf("4. Buscar libro\n");
        printf("5. Actualizar estado\n");
        printf("6. Eliminar libro\n");
        printf("7. Salir\n");
        printf("Seleccione opcion: ");
        scanf("%d", &opcion);
        limpiarBuffer();
        
        switch (opcion) {
            case 1: ingresarLibro(libros, &contador); break;
            case 2: ingresarMultiplesLibros(libros, &contador); break;
            case 3: mostrarLibros(libros, contador); break;
            case 4: buscarLibro(libros, contador); break;
            case 5: actualizarEstado(libros, contador); break;
            case 6: eliminarLibro(libros, &contador); break;
            case 7: printf("Saliendo...\n"); break;
            default: printf("Opcion invalida.\n");
        }
    } while (opcion != 7);
    return 0;
}
