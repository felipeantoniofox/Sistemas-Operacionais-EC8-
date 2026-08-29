#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t recurso_a = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t recurso_b = PTHREAD_MUTEX_INITIALIZER;

void * thread_1 ( void * arg ) {
    while (1) {
        // Ordem está de acordo com a hierarquia global: A -> B
        pthread_mutex_lock (& recurso_a ) ;
        
        // Em vez de trylock com risco de livelock, usamos lock direto seguindo a hierarquia
        pthread_mutex_lock (& recurso_b ) ;
        
        printf ("Thread 1 executou com sucesso \n") ;
        
        pthread_mutex_unlock (& recurso_b ) ;
        pthread_mutex_unlock (& recurso_a ) ;
        break; // Sai do laço após executar com sucesso
    }
    return NULL ;
}

void * thread_2 ( void * arg ) {
    while (1) {
        // CORREÇÃO: Altera a ordem para seguir rigorosamente a mesma hierarquia da Thread 1 (A -> B)
        // Isso elimina completamente o risco de deadlock e de livelock.
        pthread_mutex_lock (& recurso_a ) ;
        
        pthread_mutex_lock (& recurso_b ) ;
        
        printf ("Thread 2 executou com sucesso \n") ;
        
        pthread_mutex_unlock (& recurso_b ) ;
        pthread_mutex_unlock (& recurso_a ) ;
        break; // Sai do laço após executar com sucesso
    }
    return NULL ;
}

int main() {
    pthread_t t1, t2;

    printf("Iniciando execucao da Questao 4...\n");

    pthread_create(&t1, NULL, thread_1, NULL);
    pthread_create(&t2, NULL, thread_2, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Programa finalizado com sucesso! Sem deadlocks e sem livelocks.\n");
    return 0;
}