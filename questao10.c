#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t r1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t r2 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t r3 = PTHREAD_MUTEX_INITIALIZER;

void * t1 ( void * arg ) {
   
    pthread_mutex_lock (& r1 ) ;
    sleep (1) ;
    pthread_mutex_lock (& r2 ) ;
    
    printf ("Thread 1 executou com sucesso \n") ;
    
    pthread_mutex_unlock (& r2 ) ;
    pthread_mutex_unlock (& r1 ) ;
    return NULL ;
}

void * t2 ( void * arg ) {
  
    pthread_mutex_lock (& r1 ) ;
    sleep (1) ;
    pthread_mutex_lock (& r2 ) ;
    
    printf ("Thread 2 executou com sucesso \n") ;
    
    pthread_mutex_unlock (& r2 ) ;
    pthread_mutex_unlock (& r1 ) ;
    return NULL ;
}

void * t3 ( void * arg ) {

    pthread_mutex_lock (& r2 ) ;
    sleep (1) ;
    pthread_mutex_lock (& r3 ) ;
    
    printf ("Thread 3 executou com sucesso \n") ;
    
    pthread_mutex_unlock (& r3 ) ;
    pthread_mutex_unlock (& r2 ) ;
    return NULL ;
}

int main() {
    pthread_t thread1, thread2, thread3;

    printf("Iniciando o teste da Questao 10 com Ordem Global...\n");

    pthread_create(&thread1, NULL, t1, NULL);
    pthread_create(&thread2, NULL, t2, NULL);
    pthread_create(&thread3, NULL, t3, NULL);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    pthread_join(thread3, NULL);

    printf("Parabens! Sistema finalizado com 100%% de seguranca e zero travamentos.\n");
    return 0;
}