#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "funciones.h"
#include <stdlib.h>

void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
int validarSoloLetras(char *cadena) {
    for (int i = 0; cadena[i]; i++) {
        if (!isalpha(cadena[i]) && cadena[i] != ' ')
            return 0;
    }
    return 1;
}
int validarNumeroEntero(char *cadena) {
    for (int i = 0; cadena[i]; i++) {
        if (!isdigit(cadena[i])) return 0;
    }
    return 1;
}
int validarSoloLetrasYEspacios(char *cadena) {
    for (int i = 0; cadena[i]; i++) {
        if (!isalpha(cadena[i]) && cadena[i] != ' ')
            return 0;
    }
    return 1;
}
void ingresarMultiplesLibros(Libro libros[], int *contador) {
    int cantidad;
    int espacioDisponible = MAX_LIBROS - *contador;
    printf("\n---- REGISTRO DE MULTIPLES LIBROS ----\n");
    printf("Libros registrados: %d/%d\n", *contador, MAX_LIBROS);
    printf("Espacio disponible: %d libros\n", espacioDisponible);
    if (espacioDisponible <= 0) {
        printf("No hay espacio disponible para registrar mas libros.\n");
        return;
    }
    do {
        printf("Cuantos libros desea registrar(1-%d): ", espacioDisponible);
        scanf("%d", &cantidad);
        limpiarBuffer();

        if (cantidad < 1 || cantidad > espacioDisponible) {
            printf("ERROR: Ingrese un número entre 1 y %d.\n", espacioDisponible);
        }
    } while (cantidad < 1 || cantidad > espacioDisponible);

    for (int i = 0; i < cantidad; i++) {
        printf("\n--- Libro %d de %d ---\n", i + 1, cantidad);
        ingresarLibro(libros, contador);
    }
}
void ingresarLibro(Libro libros[], int *contador) {
    if (*contador >= MAX_LIBROS) {
        printf("No se pueden ingresar mas libros.\n");
        return;
    }
    Libro nuevo;
    char temp[200];
    // ID (alfanumérico)
    printf("Ingrese ID del libro (alfanumerico): ");
    scanf("%19s", nuevo.id);
    limpiarBuffer();

    for (int i = 0; i < *contador; i++) {
        if (strcmp(libros[i].id, nuevo.id) == 0) {
            printf("ERROR: ID ya existente.\n");
            return;
        }
    }
    // Titulo (solo letras y espacios)
    do {
        printf("Ingrese titulo del libro (solo letras): ");
        fgets(nuevo.titulo, 101, stdin);
        nuevo.titulo[strcspn(nuevo.titulo, "\n")] = 0;
        if (strlen(nuevo.titulo) == 0) {
            printf("ERROR: El titulo no puede ser vacio.\n");
        } else if (!validarSoloLetrasYEspacios(nuevo.titulo)) {
            printf("ERROR: No se permiten numeros. (Intente otra vez).\n");
        }
    } while (strlen(nuevo.titulo) == 0 || !validarSoloLetrasYEspacios(nuevo.titulo));
    // Autor (solo letras)
    do {
        printf("Ingrese autor: ");
        fgets(nuevo.autor, 51, stdin);
        nuevo.autor[strcspn(nuevo.autor, "\n")] = 0;

        if (!validarSoloLetras(nuevo.autor))
            printf("ERROR: Solo letras.\n");

    } while (!validarSoloLetras(nuevo.autor));
    // Año
    do {
        printf("Ingrese cuando se publico: ");
        fgets(temp, 200, stdin);
        temp[strcspn(temp, "\n")] = 0;
        if (!validarNumeroEntero(temp))
            printf("ERROR: Solo numeros positivos.\n");

    } while (!validarNumeroEntero(temp));

    nuevo.anio = atoi(temp);
    strcpy(nuevo.estado, "Disponible");
    libros[*contador] = nuevo;
    (*contador)++;
    printf("Libro registrado correctamente.\n");
}
void mostrarLibros(Libro libros[], int contador) {
    if (contador == 0) {
        printf("No hay libros registrados.\n");
        return;
    }
    printf("\n%-20s %-20s %-20s %-10s %-12s\n",
           "ID", "Titulo", "Autor", "Fecha", "Estado");
    printf("-------------------------------------------------------------------------------\n");

    for (int i = 0; i < contador; i++) {
        printf("%-20s %-20s %-20s %-10d %-12s\n",
               libros[i].id,
               libros[i].titulo,
               libros[i].autor,
               libros[i].anio,
               libros[i].estado);
    }
}
void buscarLibro(Libro libros[], int contador) {
    if (contador == 0) {
        printf("No hay libros para buscar.\n");
        return;
    }
    char buscar[100];
    printf("Ingrese ID o Titulo a buscar: ");
    fgets(buscar, 100, stdin);
    buscar[strcspn(buscar, "\n")] = 0;

    for (int i = 0; i < contador; i++) {
        if (strcmp(libros[i].id, buscar) == 0 ||
            strcmp(libros[i].titulo, buscar) == 0) {

            printf("\nLibro encontrado:\n");
            printf("ID: %s\nTitulo: %s\nAutor: %s\nFecha: %d\nEstado: %s\n",
                libros[i].id, libros[i].titulo, libros[i].autor,
                libros[i].anio, libros[i].estado);
            return;
        }
    }
    printf("Libro no encontrado.\n");
}
void actualizarEstado(Libro libros[], int contador) {
    char id[20];

    printf("Ingrese ID del libro: ");
    scanf("%19s", id);
    limpiarBuffer();

    for (int i = 0; i < contador; i++) {
        if (strcmp(libros[i].id, id) == 0) {
            if (strcmp(libros[i].estado, "Disponible") == 0)
                strcpy(libros[i].estado, "Prestado");
            else
                strcpy(libros[i].estado, "Disponible");

            printf("Estado actualizado.\n");
            return;
        }
    }
    printf("ID no encontrado.\n");
}
void eliminarLibro(Libro libros[], int *contador) {
    char id[20];
    printf("Ingrese ID a eliminar: ");
    scanf("%19s", id);
    limpiarBuffer();

    for (int i = 0; i < *contador; i++) {
        if (strcmp(libros[i].id, id) == 0) {
            for (int j = i; j < *contador - 1; j++) {
                libros[j] = libros[j + 1];
            }
            (*contador)--;
            printf("Libro eliminado.\n");
            return;
        }
    }
    printf("ID no encontrado.\n");
}
