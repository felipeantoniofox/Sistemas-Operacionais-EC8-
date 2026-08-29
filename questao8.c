#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t recurso_A = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t recurso_B = PTHREAD_MUTEX_INITIALIZER;


void executa_sublogica_A() {
    printf("Processando dados no Recurso A...\n");
    sleep(1);
}

void executa_sublogica_B() {
    printf("Processando dados no Recurso B...\n");
    sleep(1);
}


void * thread_trabalhadora_1 ( void * arg ) {
    printf("Thread 1: Solicitando travas na ordem global (A -> B)\n");
    
    pthread_mutex_lock(&recurso_A);
    pthread_mutex_lock(&recurso_B);
    

    executa_sublogica_A();
    executa_sublogica_B();
    
    pthread_mutex_unlock(&recurso_B);
    pthread_mutex_unlock(&recurso_A);
    
    printf("Thread 1 finalizou o trabalho com sucesso.\n");
    return NULL;
}

void * thread_trabalhadora_2 ( void * arg ) {
    printf("Thread 2: Solicitando travas exatamente na MESMA ordem global (A -> B)\n");
    

    pthread_mutex_lock(&recurso_A);
    pthread_mutex_lock(&recurso_B);
    
    executa_sublogica_B();
    executa_sublogica_A();
    
    pthread_mutex_unlock(&recurso_B);
    pthread_mutex_unlock(&recurso_A);
    
    printf("Thread 2 finalizou o trabalho com sucesso.\n");
    return NULL;
}

int main() {
    pthread_t t1, t2;

    printf("Iniciando execucao com Arquitetura de Sincronizacao Corrigida...\n");

    pthread_create(&t1, NULL, thread_trabalhadora_1, NULL);
    pthread_create(&t2, NULL, thread_trabalhadora_2, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Sistema concluido perfeitamente sem riscos de deadlock oculto!\n");
    return 0;
}