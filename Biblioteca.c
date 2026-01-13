#include <stdio.h>
#include <string.h>
#include "Biblioteca.h"

/* Variables globales */
struct Libro libros[MAX_LIBROS];
int numLibros = 0;

/* Función para quitar salto de línea de fgets */
void quitar_salto(char *s) {
    int i = 0;
    while (s[i] != '\0') {
        if (s[i] == '\n') {
            s[i] = '\0';
            break;
        }
        i++;
    }
}

/* Funciones de validación */
int leerEntero(const char *mensaje, int min, int max) {
    int x, r;
    do {
        printf("%s", mensaje);
        r = scanf("%d", &x);
        while(getchar() != '\n');

        if (r != 1 || x < min || x > max) {
            printf("Entrada invalida. Intente de nuevo.\n");
        }
    } while (r != 1 || x < min || x > max);

    return x;
}

int leerAnio(const char *mensaje, int minAnio, int maxAnio) {
    int anio, r;
    do {
        printf("%s", mensaje);
        r = scanf("%d", &anio);
        while(getchar() != '\n');

        if (r != 1) {
            printf("Error: Ingrese un numero valido.\n");
        } else if (anio < minAnio || anio > maxAnio) {
            printf("Error: El anio debe estar entre %d y %d.\n", minAnio, maxAnio);
        }
    } while (r != 1 || anio < minAnio || anio > maxAnio);

    return anio;
}

int leerCantidad(const char *mensaje) {
    int cantidad, r;
    do {
        printf("%s", mensaje);
        r = scanf("%d", &cantidad);
        while(getchar() != '\n');

        if (r != 1) {
            printf("Error: Ingrese un numero valido.\n");
        } else if (cantidad <= 0) {
            printf("Error: La cantidad debe ser positiva (no puede ser negativa ni cero).\n");
        } else if (cantidad > 1000) {
            printf("Error: La cantidad no puede exceder 1000.\n");
        }
    } while (r != 1 || cantidad <= 0 || cantidad > 1000);

    return cantidad;
}

void leerCadena(const char *mensaje, char *dest, int tam) {
    do {
        printf("%s", mensaje);
        fgets(dest, tam, stdin);
        quitar_salto(dest);

        if (strlen(dest) == 0) {
            printf("No puede estar vacio.\n");
        }
    } while (strlen(dest) == 0);
}

void menu() {
    printf("\n===== BIBLIOTECA =====\n");
    printf("1. Registrar libro\n");
    printf("2. Mostrar libros\n");
    printf("3. Buscar libro\n");
    printf("4. Actualizar estado\n");
    printf("5. Eliminar libro\n");
    printf("0. Salir\n");
}

void registrarLibro() {
    if (numLibros >= MAX_LIBROS) {
        printf("No se pueden agregar mas libros\n");
        return;
    }

    struct Libro nuevo;

    nuevo.id = leerEntero("ID del libro: ", 1, 9999);

    for (int i = 0; i < numLibros; i++) {
        if (libros[i].id == nuevo.id) {
            printf("ID duplicado\n");
            return;
        }
    }

    leerCadena("Titulo: ", nuevo.titulo, sizeof(nuevo.titulo));
    leerCadena("Autor (nombre): ", nuevo.autor.nombre, sizeof(nuevo.autor.nombre));
    leerCadena("Autor (nacionalidad): ", nuevo.autor.nacionalidad, sizeof(nuevo.autor.nacionalidad));

    nuevo.anioCompra = leerAnio("Anio de compra: ", 1500, 2100);
    nuevo.info.anioPublicacion = leerAnio("Anio de publicacion: ", 1500, 2100);
    nuevo.info.cantidad = leerCantidad("Cantidad de libros: ");

    strcpy(nuevo.estado, "Disponible");

    libros[numLibros] = nuevo;
    numLibros++;

    printf("Libro registrado correctamente\n");
}

void mostrarLibros() {
    if (numLibros == 0) {
        printf("No hay libros registrados\n");
        return;
    }

    printf("\n===== LIBROS REGISTRADOS =====\n");
    for (int i = 0; i < numLibros; i++) {
        printf("\nID: %d\n", libros[i].id);
        printf("Titulo: %s\n", libros[i].titulo);
        printf("Autor: %s (%s)\n", libros[i].autor.nombre, libros[i].autor.nacionalidad);
        printf("Anio Compra: %d\n", libros[i].anioCompra);
        printf("Anio Publicacion: %d\n", libros[i].info.anioPublicacion);
        printf("Cantidad: %d\n", libros[i].info.cantidad);
        printf("Estado: %s\n", libros[i].estado);
    }
}

void buscarLibro() {
    int id;
    
    id = leerEntero("ID del libro a buscar: ", 1, 9999);
    
    for (int i = 0; i < numLibros; i++) {
        if (libros[i].id == id) {
            printf("\n===== LIBRO ENCONTRADO =====\n");
            printf("ID: %d\n", libros[i].id);
            printf("Titulo: %s\n", libros[i].titulo);
            printf("Autor: %s (%s)\n", libros[i].autor.nombre, libros[i].autor.nacionalidad);
            printf("Anio Compra: %d\n", libros[i].anioCompra);
            printf("Anio Publicacion: %d\n", libros[i].info.anioPublicacion);
            printf("Cantidad: %d\n", libros[i].info.cantidad);
            printf("Estado: %s\n", libros[i].estado);
            return;
        }
    }
    
    printf("Libro no encontrado\n");
}

void actualizarEstado() {
    int id;
    
    id = leerEntero("ID del libro a actualizar: ", 1, 9999);
    
    for (int i = 0; i < numLibros; i++) {
        if (libros[i].id == id) {
            leerCadena("Nuevo estado (Disponible/Prestado/Dañado): ", libros[i].estado, sizeof(libros[i].estado));
            printf("Estado actualizado correctamente\n");
            return;
        }
    }
    
    printf("Libro no encontrado\n");
}

void eliminarLibro() {
    int id;
    
    id = leerEntero("ID del libro a eliminar: ", 1, 9999);
    
    for (int i = 0; i < numLibros; i++) {
        if (libros[i].id == id) {
            for (int j = i; j < numLibros - 1; j++) {
                libros[j] = libros[j + 1];
            }
            numLibros--;
            printf("Libro eliminado correctamente\n");
            return;
        }
    }
    
    printf("Libro no encontrado\n");
}
