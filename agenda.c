#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "agenda.h"

typedef struct no {
    contacto info;
    struct no *prox;
} no;

struct agenda {
    no *inicio;
    int tamanho;
};

static int compararNomes(const char *a, const char *b) {
    return _stricmp(a, b);
}

static int copiarCampo(char *destino, size_t capacidade, const char *origem) {
    size_t tamanho;

    if (origem == NULL) {
        return -1;
    }

    tamanho = strlen(origem);
    if (tamanho >= capacidade) {
        return -1;
    }

    memcpy(destino, origem, tamanho + 1);
    return 0;
}

agenda *criarAgenda(void) {
    agenda *lista = malloc(sizeof(*lista));

    if (lista == NULL) {
        return NULL;
    }

    lista->inicio = NULL;
    lista->tamanho = 0;
    return lista;
}

int inserirContacto(agenda *lista, const char *nome, const char *ddd,
                    const char *telefone, const char *email) {
    no *atual;
    no *anterior = NULL;
    no *novo;

    if (lista == NULL || nome == NULL || nome[0] == '\0' ||
        telefone == NULL || telefone[0] == '\0') {
        return -1;
    }

    for (atual = lista->inicio; atual != NULL; atual = atual->prox) {
        if (compararNomes(nome, atual->info.nome) == 0 ||
            strcmp(telefone, atual->info.telefone) == 0) {
            return -1;
        }
    }

    novo = malloc(sizeof(*novo));
    if (novo == NULL) {
        return -1;
    }

    if (copiarCampo(novo->info.nome, sizeof(novo->info.nome), nome) != 0 ||
        copiarCampo(novo->info.ddd, sizeof(novo->info.ddd), ddd) != 0 ||
        copiarCampo(novo->info.telefone, sizeof(novo->info.telefone),
                    telefone) != 0 ||
        copiarCampo(novo->info.email, sizeof(novo->info.email), email) != 0) {
        free(novo);
        return -1;
    }

    atual = lista->inicio;
    while (atual != NULL && compararNomes(atual->info.nome, nome) < 0) {
        anterior = atual;
        atual = atual->prox;
    }

    novo->prox = atual;
    if (anterior == NULL) {
        lista->inicio = novo;
    } else {
        anterior->prox = novo;
    }

    lista->tamanho++;
    return 0;
}

contacto *pesquisaContacto(agenda *lista, const char *nome,
                           const char *telefone) {
    no *atual;
    int procurarPorNome = nome != NULL && nome[0] != '\0';
    int procurarPorTelefone = telefone != NULL && telefone[0] != '\0';

    if (lista == NULL || (!procurarPorNome && !procurarPorTelefone)) {
        return NULL;
    }

    for (atual = lista->inicio; atual != NULL; atual = atual->prox) {
        if ((procurarPorNome &&
             compararNomes(nome, atual->info.nome) == 0) ||
            (procurarPorTelefone &&
             strcmp(telefone, atual->info.telefone) == 0)) {
            return &atual->info;
        }
    }

    return NULL;
}

int removerContacto(agenda *lista, const char *nome) {
    no *atual;
    no *anterior = NULL;

    if (lista == NULL || nome == NULL || nome[0] == '\0') {
        return -1;
    }

    atual = lista->inicio;
    while (atual != NULL && compararNomes(nome, atual->info.nome) != 0) {
        anterior = atual;
        atual = atual->prox;
    }

    if (atual == NULL) {
        return -1;
    }

    if (anterior == NULL) {
        lista->inicio = atual->prox;
    } else {
        anterior->prox = atual->prox;
    }

    free(atual);
    lista->tamanho--;
    return 0;
}

void listarContactos(agenda *lista) {
    no *atual;
    int numero = 1;

    if (lista == NULL) {
        printf("Agenda indisponivel.\n");
        return;
    }

    printf("\n=== Contactos (%d) ===\n", lista->tamanho);
    if (lista->inicio == NULL) {
        printf("A agenda esta vazia.\n");
        return;
    }

    for (atual = lista->inicio; atual != NULL; atual = atual->prox) {
        printf("%d. %s\n", numero++, atual->info.nome);
        printf("   DDD: %s | Telefone: %s\n", atual->info.ddd,
               atual->info.telefone);
        printf("   Email: %s\n", atual->info.email);
    }
}

void libertarAgenda(agenda *lista) {
    no *atual;

    if (lista == NULL) {
        return;
    }

    atual = lista->inicio;
    while (atual != NULL) {
        no *seguinte = atual->prox;
        free(atual);
        atual = seguinte;
    }

    free(lista);
}
