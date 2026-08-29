#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t recurso_x = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t recurso_y = PTHREAD_MUTEX_INITIALIZER;

int estado = 1; // Variável de controle

void * processo_a ( void * arg ) {
    if ( estado == 1 ) {
        // Ordem está de acordo com a hierarquia global: X -> Y
        pthread_mutex_lock (& recurso_x ) ;
        sleep (1) ;
        pthread_mutex_lock (& recurso_y ) ;
        
        printf ("Processo A executou caminho 1\n") ;
        
        pthread_mutex_unlock (& recurso_y ) ;
        pthread_mutex_unlock (& recurso_x ) ;
    } else {
        // CORREÇÃO: Mesmo se o estado mudar, mantém-se a ordem global X -> Y
        pthread_mutex_lock (& recurso_x ) ;
        sleep (1) ;
        pthread_mutex_lock (& recurso_y ) ;
        
        printf ("Processo A executou caminho 2\n") ;
        
        pthread_mutex_unlock (& recurso_y ) ;
        pthread_mutex_unlock (& recurso_x ) ;
    }
    return NULL ;
}

void * processo_b ( void * arg ) {
    // Thread proposta no item (c) devidamente corrigida para evitar deadlock.
    // Ela também precisa respeitar a hierarquia global: X -> Y
    pthread_mutex_lock (& recurso_x ) ;
    sleep (1) ;
    pthread_mutex_lock (& recurso_y ) ;
    
    printf ("Processo B executou com seguranca\n") ;
    
    pthread_mutex_unlock (& recurso_y ) ;
    pthread_mutex_unlock (& recurso_x ) ;
    return NULL ;
}

int main() {
    pthread_t t_a, t_b;

    printf("Iniciando execucao concorrente da Questao 3...\n");

    pthread_create(&t_a, NULL, processo_a, NULL);
    pthread_create(&t_b, NULL, processo_b, NULL);

    pthread_join(t_a, NULL);
    pthread_join(t_b, NULL);

    printf("Programa concluido com sucesso! Risco de deadlock eliminado.\n");
    return 0;
}