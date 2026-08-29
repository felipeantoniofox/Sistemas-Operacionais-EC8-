#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t m1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t m2 = PTHREAD_MUTEX_INITIALIZER;

void * t1 ( void * arg ) {
    
    pthread_mutex_lock (& m1 ) ;
    sleep (1) ; // Simula processamento
    pthread_mutex_lock (& m2 ) ;
    
    printf ("t1 executou com sucesso \n") ;
    
    pthread_mutex_unlock (& m2 ) ;
    pthread_mutex_unlock (& m1 ) ;
    
    return NULL ;
}

void * t2 ( void * arg ) {
 
    pthread_mutex_lock (& m1 ) ;
    sleep (1) ; // Simula processamento
    pthread_mutex_lock (& m2 ) ;
    
    printf ("t2 executou com sucesso \n") ;
    
    pthread_mutex_unlock (& m2 ) ;
    pthread_mutex_unlock (& m1 ) ;
    
    return NULL ;
}

int main() {
    pthread_t thread1, thread2;

    printf("Iniciando execucao consistente (sem timeouts)...\n");

    pthread_create(&thread1, NULL, t1, NULL);
    pthread_create(&thread2, NULL, t2, NULL);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    printf("Programa finalizado! Ordem global garantiu a integridade.\n");
    return 0;
}