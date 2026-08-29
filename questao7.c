#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t diretorio_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t impressora_mutex = PTHREAD_MUTEX_INITIALIZER;

int arquivos_no_spool = 0; // Representa o número de arquivos na fila

void * processo_usuario ( void * arg ) {
    long id = (long)arg;
    
    // O usuário SÓ mexe no diretório de spool. Ele entra, joga o arquivo na fila e sai.
    pthread_mutex_lock (& diretorio_mutex ) ;
    arquivos_no_spool++;
    printf ("Processo %ld: Arquivo enviado para o Spooler (Fila: %d)\n", id, arquivos_no_spool) ;
    pthread_mutex_unlock (& diretorio_mutex ) ;
    
    return NULL ;
}

void * spooler ( void * arg ) {
    while (1) {
        // O spooler verifica se tem algo na fila periodicamente
        pthread_mutex_lock (& diretorio_mutex ) ;
        
        if ( arquivos_no_spool > 0 ) {
            printf ("Spooler: Arquivo detectado. Preparando impressao...\n") ;
            arquivos_no_spool--;
            pthread_mutex_unlock (& diretorio_mutex ) ; // Solta o diretório antes de imprimir!
            
            // Só o spooler toca na impressora física diretamente
            pthread_mutex_lock (& impressora_mutex ) ;
            printf ("Spooler: Imprimindo documento fisicamente...\n") ;
            sleep (1) ; // Simula o tempo de impressão
            pthread_mutex_unlock (& impressora_mutex ) ;
            
            printf ("Spooler: Impressao concluida.\n") ;
        } else {
            pthread_mutex_unlock (& diretorio_mutex ) ;
            // Se a fila estiver vazia, descansa um pouco para não fritar o processador
            usleep(100000); 
        }
    }
    return NULL ;
}

int main() {
    pthread_t t_spooler, t_usuario1, t_usuario2;

    printf("Iniciando Sistema de Spooling Seguro...\n");

    // Inicializa o daemon do spooler
    pthread_create(&t_spooler, NULL, spooler, NULL);
    
    sleep(1); // Deixa o spooler iniciar

    // Cria processos de usuários enviando documentos
    pthread_create(&t_usuario1, NULL, processo_usuario, (void *)1);
    pthread_create(&t_usuario2, NULL, processo_usuario, (void *)2);

    pthread_join(t_usuario1, NULL);
    pthread_join(t_usuario2, NULL);

    // Deixa o spooler terminar de processar o que ficou na fila
    sleep(3); 

    printf("Todos os processos usaram o spooler de forma limpa e segura!\n");
    return 0;
}