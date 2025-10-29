*********************************************************************
*Archivo: challenge03.c
*Autor: Santiago Jose Hernandez
*Universidad: Pontificia Universidad Javeriana
*Asignatura: Sistemas operativos
*Fecha: 2025-10-28
Descripción: Calcula la suma de cuadrados
*********************************************************************

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

int acumulado = 0;

void *cuadrados(void *x) {
    int xi = (intptr_t) x;
    acumulado += xi * xi;
    return NULL;
}

int main(void) {
    pthread_t hilos[20];

    for (int i = 0; i < 20; i++) {
        pthread_create(&hilos[i], NULL, cuadrados, (void *)(intptr_t)(i + 1));
    }

    for (int i = 0; i < 20; i++) {
        pthread_join(hilos[i], NULL);
    }

    printf("suma de cuadrados (no protegido) = %d\n", acumulado);
    return 0;
}
