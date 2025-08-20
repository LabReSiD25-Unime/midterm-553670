// Questa funzione serve a convertire una stringa in tre valori separati.

#include "header.h"

void separa_stringa(const char* input, char* comando, int* numero, char* testo) {
    int i = 0;

    // p rende le lettere iniziali
    while (isalpha(input[i])) {
        comando[i] = input[i];
        i++;
    }
    comando[i] = '\0';

    // prende i numeri e li converte in intero
    char numero_str[100];
    int j = 0;
    while (isdigit(input[i])) {
        numero_str[j++] = input[i++];
    }
    numero_str[j] = '\0';
    *numero = atoi(numero_str);  // conversione a intero

    // prende il resto del testo
    strcpy(testo, input + i);
}