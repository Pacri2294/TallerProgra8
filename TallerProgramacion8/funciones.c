#include <stdio.h>
#include "funciones.h" 
#include "lecturas.h" 


int ingresar_datos(char nombres[][MAXNOMBRE], float tiempoFab[], float cantRecursos[], int cont) {
    if (cont >= NUMProductos) {
        printf("\nInventario lleno. Maximo %d productos.\n", NUMProductos);
        return cont;
    }
    
    printf("\n--- Ingresar Nuevo Producto #%d ---\n", cont + 1);
    if (scanf("%49s", nombres[cont]) != 1) {
    printf("Error en la lectura del nombre.\n");
}

    printf("--- Tiempo de fabricacion de %s ---\n", nombres[cont]);
    tiempoFab[cont] = leerFloatValidado("Ingrese el tiempo de fabricacion en horas (0.0 o mas): ", 0.0, 1000000.0);
    printf("--- Recursos necesarios para %s ---\n", nombres[cont]);
    cantRecursos[cont] = leerFloatValidado("Ingrese la cantidad de recursos en unidades (0.0 o mas): ", 0.0, 1000000.0);
    printf("Producto agregado con exito.\n");
    return cont + 1;
}

int buscarProducto(char nombres[][MAXNOMBRE], float tiempoFab[], float cantRecursos[], int cont) {
    if (cont == 0) {
        printf("\nNo hay productos registrados.\n");
        return -1; 
    }

    char buscado[MAXNOMBRE];
    printf("\nIngrese el nombre del producto a buscar: ");
    if (scanf("%49s", buscado) != 1) {
         printf("Error en la lectura del nombre a buscar\n");
         while (getchar() != '\n');
         return -1;
    }
    while (getchar() != '\n'); 

    for (int i = 0; i < cont; i++) {
        int j = 0;
        while (nombres[i][j] == buscado[j] && nombres[i][j] != '\0' && buscado[j] != '\0' && j < MAXNOMBRE) {
            j++;
        }
        if (nombres[i][j] == '\0' && buscado[j] == '\0') {
            printf("\nProducto encontrado: %s\n", nombres[i]);
            return i; 
        }
    }
    printf("\nProducto no encontrado.\n");
    return -1;
}

void editarInfo(char nombres[][MAXNOMBRE], float tiempoFab[], float cantRecursos[], int indiceDelProducto) {
    if (indiceDelProducto < 0) {
        printf("No se puede editar, indice de producto invalido.\n");
        return;
    }
    
    char nuevoNombre[MAXNOMBRE];
    int opcion;

    float *ptiempo = &tiempoFab[indiceDelProducto];
    float *precursos = &cantRecursos[indiceDelProducto];
    
    printf("\n--- Editando: %s ---\n", nombres[indiceDelProducto]);
    do {
        printf("\nQue desea modificar?\n");
        printf("1. Nombre del producto \n");
        printf("2. Tiempo de fabricacion\n");
        printf("3. Cantidad de recursos \n");
        printf("4. Salir y finalizar edicion\n");

        opcion = leerEnteroValidado("Ingrese que desea editar: ", 1, 4);

        switch (opcion) {
            case 1:
                printf("Ingrese el nuevo nombre:");
                if (scanf("%49s", nuevoNombre) != 1) { 
                    printf("Error al leer la entrada del nombre.\n");
                    while (getchar() != '\n'); 
                    break;
                }
                while (getchar() != '\n');

                int k = 0;
                while (nuevoNombre[k] != '\0' && k < MAXNOMBRE - 1) {
                    nombres[indiceDelProducto][k] = nuevoNombre[k];
                    k++;
                }
                nombres[indiceDelProducto][k] = '\0'; 
                
                printf("Nombre actualizado a: %s\n", nombres[indiceDelProducto]);
                break;

            case 2:
                *ptiempo = leerFloatValidado("Ingrese el nuevo tiempo de fabricacion (debe ser mayor o igual a 0). Valor actual: ", 0.0, 1000000.0);
                printf("Tiempo de fabricacion actualizado a %.2f.\n", *ptiempo);
                break;

            case 3:
                *precursos = leerFloatValidado("Ingrese la nueva cantidad de recursos (debe ser mayor o igual a 0). Valor actual: ", 0.0, 1000000.0);
                printf("Cantidad de recursos actualizada a %.2f.\n", *precursos);
                break;

            case 4:
                printf("Saliendo al menu principal.\n");
                break;

            default:
                break; 
        }
        
    } while (opcion != 4);
}

int eliminarProducto(char nombres[][MAXNOMBRE], float tiempoFab[], float cantRecursos[], int cont, int indiceDelProducto) {
    
    if (indiceDelProducto < 0 || indiceDelProducto >= cont) {
        printf("Error, indice de producto invalido.\n");
        return cont; 
    }

    printf("\n--- Eliminando producto: %s ---\n", nombres[indiceDelProducto]);
    
    for (int i = indiceDelProducto; i < cont - 1; i++) {
        int k = 0;
        while (nombres[i + 1][k] != '\0') {
            nombres[i][k] = nombres[i + 1][k]; 
            k++;
        }
        nombres[i][k] = '\0'; 
        
        tiempoFab[i] = tiempoFab[i + 1];
        cantRecursos[i] = cantRecursos[i + 1];
    }
    
    printf("Datos del producto eliminados correctamente.\n");
    return cont - 1; 
}

void calcularEspecificaciones(float tiempoFab[], float cantRecursos[], int cont) {
    if (cont == 0) {
        printf("\nNo hay productos registrados para calcular las especificaciones.\n");
        return;
    }

    float tiempoTotalRequerido = 0.0f;
    float recursosTotalesRequeridos = 0.0f;

    for (int i = 0; i < cont; i++) {
        tiempoTotalRequerido += tiempoFab[i];
        recursosTotalesRequeridos += cantRecursos[i];
    }
    printf("\n--- Requerimientos totales para %d productos ---\n", cont);
    printf(" El tiempo total de fabricacion requerido: %.2f horas\n", tiempoTotalRequerido);
    printf(" La cantidad total de recursos necesarios: %.2f unidades\n", recursosTotalesRequeridos);


    printf("\n--- Analisis de capacidad de la fabrica ---\n");
    
    if (tiempoTotalRequerido <= TiempoFabrica) {
        printf("TIEMPO: La fabrica tiene suficiente tiempo para cumplir con el requerimiento\n");
    } else {
        printf("TIEMPO: La fabrica NO puede cumplir con el tiempo total. Se requieren %.2f horas mas.\n", tiempoTotalRequerido - TiempoFabrica);
    }

    if (recursosTotalesRequeridos <= Recursos) {
        printf("RECURSOS: La fabrica tiene suficientes recursos para cumplir con el requerimiento\n");
    } else {
        printf("RECURSOS: La fabrica NO puede cumplir con la cantidad de recursos. Se requieren %.2f unidades mas.\n", recursosTotalesRequeridos - Recursos);
    }

    if (tiempoTotalRequerido <= TiempoFabrica && recursosTotalesRequeridos <= Recursos) {
        printf("\n /// La fabrica PUEDE cumplir con la demanda ///\n");
    } else {
        printf("\n /// La fabrica NO puede cumplir con la demanda debido a limites de tiempo o recursos ///\n");
    }
}