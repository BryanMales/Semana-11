#ifndef FUNCIONES_H
#define FUNCIONES_H

#define MAX_LIBROS 10

typedef struct {
    char id[20];              // alfanumérico
    char titulo[101];
    char autor[51];
    int anio;
    char estado[15];          // "Disponible" o "Prestado"
} Libro;
typedef struct {
    int librosRegistrados;
    int librosActualizados;
    int librosEliminados;
} Estadisticas;
typedef struct {
    Libro libro;
    char fecha_registro[20];
} RegistroLibro;
void limpiarBuffer();
int validarSoloLetras(char *cadena);
int validarNumeroEntero(char *cadena);
int validarSoloLetrasYEspacios(char *cadena);
void ingresarMultiplesLibros(Libro libros[], int *contador);
void ingresarLibro(Libro libros[], int *contador);
void mostrarLibros(Libro libros[], int contador);
void buscarLibro(Libro libros[], int contador);
void actualizarEstado(Libro libros[], int contador);
void eliminarLibro(Libro libros[], int *contador);
#endif
