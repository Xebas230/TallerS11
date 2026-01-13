#include <stdio.h>
#include "Biblioteca.h"

int main() {
    int opcion;

    do {
        menu();
        opcion = leerEntero("Opcion: ", 0, 5);

        switch (opcion) {
        case 1:
            registrarLibro();
            break;
        case 2:
            mostrarLibros();
            break;
        case 3:
            buscarLibro();
            break;
        case 4:
            actualizarEstado();
            break;
        case 5:
            eliminarLibro();
            break;
        case 0:
            printf("Saliendo...\n");
            break;
        default:
            printf("Opcion invalida\n");
        }
    } while (opcion != 0);

    return 0;
}
