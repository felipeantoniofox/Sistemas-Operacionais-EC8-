#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t meu_mutex;

void * funcao_recursiva(int n) {
    
    pthread_mutex_lock(&meu_mutex);
    
    if (n > 0) {
        printf("Executando nivel recursivo: %d\n", n);
        sleep(1);
        funcao_recursiva(n - 1);
    }
    
 
    pthread_mutex_unlock(&meu_mutex);
    return NULL;
}

int main() {
    pthread_t t1;
    pthread_mutexattr_t attr;
    
    // Configura o mutex para ser explicitamente recusivo
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&meu_mutex, &attr);

    printf("Iniciando funcao recursiva com trava especial...\n");
    int parametro = 3;
    pthread_create(&t1, NULL, (void *(*)(void *))funcao_recursiva, (void *)(long)parametro);
    pthread_join(t1, NULL);

    // Limpa os recursos do mutex
    pthread_mutex_destroy(&meu_mutex);
    pthread_mutexattr_destroy(&attr);

    printf("Programa finalizado com sucesso usando Mutex Recursivo!\n");
    return 0;
}