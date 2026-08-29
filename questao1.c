#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t conta1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t conta2 = PTHREAD_MUTEX_INITIALIZER;

void *transferencia_1(void *arg) {
    // Solicita as travas na ordem: conta1 -> conta2
    pthread_mutex_lock(&conta1);
    sleep(1);
    pthread_mutex_lock(&conta2);
    
    printf("Transferencia 1 concluida\n");
    
    // Libera na ordem inversa por boa prática
    pthread_mutex_unlock(&conta2);
    pthread_mutex_unlock(&conta1);
    return NULL;
}

void *transferencia_2(void *arg) {
    // Correção para o problema é á quebra da espera circular. 
    // Agora solicita as travas na MESMA ordem que a transferencia_1: conta1 -> conta2
    pthread_mutex_lock(&conta1);
    sleep(1);
    pthread_mutex_lock(&conta2);
    
    printf("Transferencia 2 concluida\n");
    
    pthread_mutex_unlock(&conta2);
    pthread_mutex_unlock(&conta1);
    return NULL;
}

int main() {
    pthread_t t1, t2;

    printf("Iniciando as transferencias...\n");

    // Cria as duas threads
    pthread_create(&t1, NULL, transferencia_1, NULL);
    pthread_create(&t2, NULL, transferencia_2, NULL);

    // Aguarda as threads finalizarem
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Ambas as transferencias foram concluidas sem deadlocks!\n");

    return 0;
}