#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t fila_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t estat_mutex = PTHREAD_MUTEX_INITIALIZER;

void atualizar_estatisticas() {
    pthread_mutex_lock(&estat_mutex);
    printf("Estatisticas atualizadas...\n");
    usleep(1000);
    pthread_mutex_unlock(&estat_mutex);
}

void *produtor(void *arg) {
    printf("Produtor: Tentando travar fila...\n");
    pthread_mutex_lock(&fila_mutex);
    usleep(1000);
    
    printf("Produtor: Fila travada. Chamando atualizar_estatisticas...\n");
    atualizar_estatisticas();
    
    pthread_mutex_unlock(&fila_mutex);
    printf("Produtor: Finalizado e destravado.\n");
    return NULL;
}

void *manutencao(void *arg) {
    // CORREÇÃO DO PROBLEMA: A ordem das travas agora é a mesma do produtor.
    // Primeiro trava a fila, depois a estatística.
    printf("Manutencao: Tentando travar fila...\n");
    pthread_mutex_lock(&fila_mutex);
    
    printf("Manutencao: Fila travada. Tentando travar estatistica...\n");
    pthread_mutex_lock(&estat_mutex);
    usleep(1000);
    
    // Libera na ordem inversa
    pthread_mutex_unlock(&estat_mutex);
    pthread_mutex_unlock(&fila_mutex);
    printf("Manutencao: Finalizado e destravado.\n");
    return NULL;
}

int main() {
    pthread_t t_produtor, t_manutencao;

    printf("Iniciando threads...\n");

    // Cria as duas threads
    pthread_create(&t_produtor, NULL, produtor, NULL);
    pthread_create(&t_manutencao, NULL, manutencao, NULL);

    // Aguarda as threads terminarem
    pthread_join(t_produtor, NULL);
    pthread_join(t_manutencao, NULL);

    printf("Programa finalizado com sucesso. Sem deadlocks!\n");

    return 0;
}