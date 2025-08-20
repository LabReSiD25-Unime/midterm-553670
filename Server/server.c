#include "header.h"

//creo struttura mutex
pthread_mutex_t lock;

void* thread(void* fd){
    char buffer[BUFFER_SIZE];
    int fd_client = (int)(intptr_t)fd;

    while (1) {
        int n = read(fd_client, buffer, BUFFER_SIZE - 1);
        if (n <= 0) {
            printf("Client disconnesso\n");
            close(fd_client);
            break;
        }
        buffer[n] = '\0';

        printf("\n");
        printf("Client %d, ricevuto: %s", fd_client, buffer);
        
        buffer[strcspn(buffer, "\r\n")] = '\0';

        pthread_mutex_lock(&lock); 
        
        printf("Operazione dal client %d:\n", fd_client);
        
        if(strcmp(buffer, "LIST") == 0){
            LIST(fd_client);
        } else {
            char comando[100], causale[100];
            int numero = 0;
            separa_stringa(buffer, comando, &numero, causale);

            if(strcmp(comando, "ADD") == 0){
                ADD(fd_client, numero, causale); //qui il numero si riferisce all'importo
            }
            if(strcmp(comando, "DEL") == 0){    //qui il numero si riferisce all'id, la causale non viene presa in considerazione
                DEL(fd_client, numero);
            }
            if(strcmp(comando, "UPDATE") == 0){    //qui il numero si riferisce all'id
                UPDATE(fd_client, numero, causale);
            }
        }
        pthread_mutex_unlock(&lock); 

        write(fd_client, "OK\n", 4);
    }

    close(fd_client);
    pthread_exit(NULL);
    return 0;
}

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen = sizeof(cli_addr);
    char buffer[BUFFER_SIZE];

    // crea il socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Configura l'indirizzo del server
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // collega il socket alla porta
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // mette il socket in ascolto
    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server senza attesa attiva in ascolto su porta %d...\n", PORT);

    while (1) {
        // accetta una connessione in modo bloccante
        if ((newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen)) < 0) {
            perror("accept failed");
            continue;
        }

        printf("Nuovo client connesso\n");
        pthread_t thread_id;

        pthread_create(&thread_id, NULL, thread, (void*)(intptr_t)newsockfd);
    }

    close(sockfd);
    return 0;
}
