#include "header.h"


// aggiunge un nodo in fondo alla lista
void aggiungiNodo(Nodo** head, int id, int importo, const char* comando, const char* causale) {
    Nodo* nuovo = (Nodo*)malloc(sizeof(Nodo));
    nuovo->id_movimento = id;
    nuovo->importo = importo;
    nuovo->comando = strdup(comando);
    nuovo->causale = strdup(causale);
    nuovo->prev = NULL;
    nuovo->next = NULL;

    if (*head == NULL) {
        *head = nuovo;
    } else {
        Nodo* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = nuovo;
        nuovo->prev = temp;
    }
}

//Rimuove un nodo con un dato id
int rimuoviNodo(Nodo** head, int id) {
    Nodo* temp = *head;

    while (temp != NULL && temp->id_movimento != id) {
        temp = temp->next;
    }

    if (temp == NULL) {
        return 0;
    }

    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    } else {
        *head = temp->next;
    }

    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
    }

    free(temp->comando);
    free(temp->causale);
    free(temp);
    return 1;
}

// cerca un nodo con un dato id
Nodo* cercaNodo(Nodo* head, int id) {
    Nodo* temp = head;
    while (temp != NULL) {
        if (temp->id_movimento == id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

// Modifica la causale di un nodo dato l'id
int modificaCausale(Nodo* head, int id, const char* nuova_causale) {
    Nodo* temp = head;
    while (temp != NULL) {
        if (temp->id_movimento == id) {
            free(temp->causale);
            temp->causale = strdup(nuova_causale);
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

// stampa l'intera lista
void stampaLista(Nodo* head) {
    Nodo* temp = head;
    printf("===== LISTA MOVIMENTI =====\n");
    while (temp != NULL) {
        printf("ID: %d | Importo: %d | Comando: %s | Causale: %s\n",
               temp->id_movimento, temp->importo, temp->comando, temp->causale);
        temp = temp->next;
    }
    printf("===========================\n");
}

// libera tutta la memoria della lista
void liberaLista(Nodo* head) {
    while (head != NULL) {
        Nodo* temp = head;
        head = head->next;
        free(temp->comando);
        free(temp->causale);
        free(temp);
    }
}