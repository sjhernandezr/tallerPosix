*********************************************************************
*Archivo: challenge03.c
*Autor: Santiago Jose Hernandez
*Universidad: Pontificia Universidad Javeriana
*Asignatura: Sistemas operativos
*Fecha: 2025-10-28

*********************************************************************
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NTHREADS 10

pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
int counter = 0;

void *thread_function(void *arg) {
    int i = *(int *)(arg);
    printf("Thread number: %d | ThreadID %lu\n", i, (unsigned long) pthread_self());
    pthread_mutex_lock(&mutex1);
    counter++;
    pthread_mutex_unlock(&mutex1);
    return NULL;
}

int main(void) {
    pthread_t thread_id[NTHREADS];
    int idx[NTHREADS];

    for (int i = 0; i < NTHREADS; i++) {
        idx[i] = i + 1;
        pthread_create(&thread_id[i], NULL, thread_function, &idx[i]);
    }

    for (int i = 0; i < NTHREADS; i++) {
        pthread_join(thread_id[i], NULL);
    }

    printf("final counter value: %d\n", counter);
    return 0;
}
