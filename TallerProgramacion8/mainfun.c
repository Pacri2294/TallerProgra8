#include <stdio.h>
#include "funciones.h"
#include "lecturas.h" 

int main(){

    char nombresProductos[NUMProductos][MAXNOMBRE] = {0};
    float tiempoFabricacion[NUMProductos] = {0};
    float cantidadRecursos[NUMProductos]={0};
    int contProductos = 0;

    int opcion;

    do {
        printf("\n--------------------------------\n");
        printf("         FABRICA PEPITO       \n");
        printf("----------------------------------\n");
        printf("1. Ingresar datos del producto\n");
        printf("2. Editar datos\n");
        printf("3. Eliminar productos\n");
        printf("4. Especificaciones de la fabricacion\n");
        printf("5. Salir\n");
        printf("----------------------------------\n");

        opcion = leerEnteroValidado("Seleccione una opcion: ", 1, 5);
        int indiceProdBuscado;

        switch (opcion) {

            case 1:
                contProductos = ingresar_datos(nombresProductos, tiempoFabricacion, cantidadRecursos, contProductos);
                break;

            case 2:
                if (contProductos > 0) {
                    indiceProdBuscado = buscarProducto(nombresProductos, tiempoFabricacion, cantidadRecursos, contProductos);
                    if (indiceProdBuscado != -1) {
                         editarInfo(nombresProductos, tiempoFabricacion, cantidadRecursos, indiceProdBuscado);
                    }
                } else {
                    printf("\nNo hay productos registrados para editar.\n");
                }
                break;

            case 3:
                if (contProductos > 0) {
                    indiceProdBuscado = buscarProducto(nombresProductos, tiempoFabricacion, cantidadRecursos, contProductos);
                    if (indiceProdBuscado != -1) {
                        contProductos = eliminarProducto(nombresProductos, tiempoFabricacion, cantidadRecursos, contProductos, indiceProdBuscado);
                    }
                } else {
                    printf("\nNo hay productos registrados para eliminar.\n");
                }
                break;

            case 4:
                calcularEspecificaciones(tiempoFabricacion, cantidadRecursos, contProductos);
                break;

            case 5:
                printf("\nHasta luego,adiossssss\n");
                break;
        }
    } while (opcion != 5);

    return 0;
}