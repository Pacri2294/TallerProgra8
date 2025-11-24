
#include <stdio.h>
//Validar ingreso de numeros enteros
int leerEnteroValidado(const char mensaje[], int min, int max) {
    int valor;
    int valido = 0;

    while (!valido) {
        printf("%s", mensaje);

        if (scanf("%d", &valor) == 1) {
            if (valor >= min && valor <= max)
                valido = 1;
            else
                printf("\nDebe estar entre %d y %d.\n", min, max);
        } else {
            printf("\nEntrada invalida. Debe ingresar un numero.\n");
        }

        while (getchar() != '\n');
    }
    return valor;
}
//validar ingreso de numeros flotantes
float leerFloatValidado(const char mensaje[], float min, float max) {
    float valor;
    int valido = 0;

    while (!valido) {
        printf("%s", mensaje);
        if (scanf("%f", &valor) == 1) {
            if (valor >= min && valor <= max)
                valido = 1;
            else
                printf("\nDebe estar entre %.2f y %.2f.\n", min, max);
        } else {
            printf("\nEntrada invalida. Debe ingresar un numero.\n");
        }
        while (getchar() != '\n');
    }
    return valor;
}