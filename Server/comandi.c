#include "header.h"

Nodo* lista = NULL;
int n_movimenti = 1;

// utilizzo: ADD10PAGHETTA
void ADD(int fd_client, int importo, char* causale){
    aggiungiNodo(&lista, n_movimenti, importo, "ADD", causale);
    n_movimenti += 1;
    printf("Aggiunto movimento:\n->ID: %d | Importo: %d | Comando: ADD | Causale: %s\n", n_movimenti - 1, importo, causale);
}

// utilizzo: DEL1 (1 è l'id del nodo)
void DEL(int fd_client, int id_nodo){
    if(rimuoviNodo(&lista, id_nodo)){
        printf("Rimosso nodo con ID: %d\n", id_nodo);
    } else {
        printf("Movimento con ID %d non trovato.\n", id_nodo);
    };
}

// utilizzo: UPDATE1TERZAPAGHETTA (1 è l'id del nodo)
void UPDATE(int fd_client, int id_nodo, char* nuova_causale){
    if(modificaCausale(lista, id_nodo, nuova_causale)){
        printf("Modificata causale del movimento con ID: %d, in %s\n", id_nodo, nuova_causale);
    } else {
        printf("Movimento con ID %d non trovato.\n", id_nodo);
    };
}

// utilizzo: LIST
void LIST(int fd_client){
    stampaLista(lista);
}