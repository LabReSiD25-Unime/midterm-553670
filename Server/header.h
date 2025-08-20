#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>

#define PORT 8081
#define BUFFER_SIZE 256
#define NUM_THREADS 10

// definisco il tipo nodo
typedef struct nodo {
    int id_movimento;
    int importo;
    char* comando;
    char* causale;
    struct nodo* prev;
    struct nodo* next;
} Nodo;

extern Nodo* lista;
extern int n_movimenti;

// Funzioni della lista doppiamente concatenata
void aggiungiNodo(Nodo** head, int id, int importo, const char* comando, const char* causale);
int rimuoviNodo(Nodo** head, int id);
Nodo* cercaNodo(Nodo* head, int id);
int modificaCausale(Nodo* head, int id, const char* nuova_causale);
void stampaLista(Nodo* head);
void liberaLista(Nodo* head);

// Gestione thread
void* thread(void* fd);

// Comandi
void ADD(int fd_client, int importo, char* causale);
void DEL(int fd_client, int id_nodo);
void UPDATE(int fd_client, int id_nodo, char* nuova_causale);
void LIST(int fd_client);

// Funzioni generali
void separa_stringa(const char* input, char* comando, int* numero, char* testo);

#endif
