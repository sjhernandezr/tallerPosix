*********************************************************************
Archivo: challenge08.c
Autor: Santiago José Hernández
Universidad: Pontificia Universidad Javeriana
Asignatura: Sistemas operativos
Fecha: 2025-10-29
Descripción: Variación del 07
*********************************************************************

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

pthread_mutex_t mutexVar = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t  varCondition = PTHREAD_COND_INITIALIZER;

int  valor = 100;
bool notificar = false;

void *reportar(void *unused) {
    pthread_mutex_lock(&mutexVar);
    while (!notificar) {
        pthread_cond_wait(&varCondition, &mutexVar);
    }
    pthread_mutex_unlock(&mutexVar);
    printf("el valor es %d\n", valor);
    return NULL;
}

void *asignar(void *unused) {
    valor = 20;
    pthread_mutex_lock(&mutexVar);
    notificar = true;
    pthread_cond_signal(&varCondition);
    pthread_mutex_unlock(&mutexVar);
    return NULL;
}

int main(void) {
    pthread_t reporte, asigne;
    pthread_create(&reporte, NULL, reportar, NULL);
    pthread_create(&asigne, NULL, asignar, NULL);
    pthread_join(reporte, NULL);
    pthread_join(asigne, NULL);
    return 0;
}
