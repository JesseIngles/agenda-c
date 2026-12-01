#include <stdlib.h>
#include <string.h>
#include "agenda.h"

typedef struct no {
    contacto info;
    struct no *prox;
} no;

typedef struct agenda {
    no* inicio;
    int tamanho;
} agenda;


void ordernarLista(agenda* Agenda){

}


int inserirContacto(agenda* lista, char* nome, char* ddd, char* telefone, char* email) {
    if (lista == NULL) return -1;

    no* Agenda = lista->inicio;

    while (Agenda != NULL) {
        if (strcmp(nome, Agenda->info.nome) == 0 ||
            strcmp(telefone, Agenda->info.telefone) == 0) {
            return -1;
        }

        Agenda = Agenda->prox;
    }

    no* novoNo = malloc(sizeof(no));

    if (novoNo == NULL) return -1;

    strcpy(novoNo->info.nome, nome);
    strcpy(novoNo->info.ddd, ddd);
    strcpy(novoNo->info.telefone, telefone);
    strcpy(novoNo->info.email, email);

    novoNo->prox = NULL;

    if (lista->inicio == NULL) {
        lista->inicio = novoNo;
    } else {
        Agenda = lista->inicio;

        while (Agenda->prox != NULL) {
            Agenda = Agenda->prox;
        }

        Agenda->prox = novoNo;
    }

    lista->tamanho++;

    ordernarLista(lista);

    return 0;
}

int removerContacto(agenda* lista, char* nome){
    return 1;
}



