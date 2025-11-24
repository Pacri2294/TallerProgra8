#define NUMProductos 5
#define MAXNOMBRE 50
#define Recursos 100.0f
#define TiempoFabrica 120.0f // OJO es en horas


int ingresar_datos(char nombres[][MAXNOMBRE], float tiempoFab[], float cantRecursos[], int cont);
int buscarProducto(char nombres[][MAXNOMBRE], float tiempoFab[], float cantRecursos[], int cont);
void editarInfo(char nombres[][MAXNOMBRE], float tiempoFab[], float cantRecursos[], int indiceDelProducto);
int eliminarProducto(char nombres[][MAXNOMBRE], float tiempoFab[], float cantRecursos[], int cont, int indiceDelProducto);

void calcularEspecificaciones(float tiempoFab[], float cantRecursos[], int cont);