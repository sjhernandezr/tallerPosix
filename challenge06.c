*********************************************************************
*Archivo: challenge06.c
*Autor: Santiago José Hernández
*Universidad: Pontificia Universidad Javeriana
*Asignatura: Sistemas operativos
*Fecha: 2025-10-29
*Descripción: Mismo ejercicio del 05 pero usando un mutex
*********************************************************************

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

pthread_mutex_t acumuladoMutex = PTHREAD_MUTEX_INITIALIZER;
int acumulado = 0;

void *cuadrados(void *x) {
    int xi = (intptr_t) x;
    pthread_mutex_lock(&acumuladoMutex);
    acumulado += xi * xi;
    pthread_mutex_unlock(&acumuladoMutex);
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

    printf("suma de cuadrados (protegido) = %d\n", acumulado);
    return 0;
}
