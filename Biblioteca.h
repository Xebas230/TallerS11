#define MAX_LIBROS 10

struct Autor {
    char nombre[50];
    char nacionalidad[30];
};

struct Libro {
    int id;
    char titulo[100];
    struct Autor autor;
    int anioCompra;
    char estado[12];

    struct {
        int anioPublicacion;
        int cantidad;
    } info;
};

/* Prototipos */
void menu();
void registrarLibro();
void mostrarLibros();
void buscarLibro();
void eliminarLibro();
void actualizarEstado();
void quitar_salto(char *s);

/* Validaciones */
int leerEntero(const char *mensaje, int min, int max);
int leerAnio(const char *mensaje, int minAnio, int maxAnio);
int leerCantidad(const char *mensaje);
void leerCadena(const char *mensaje, char *dest, int tam);
