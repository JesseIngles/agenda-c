#ifndef AGENDA_H
#define AGENDA_H

typedef struct contacto {
    char nome[50];
    char ddd[5];
    char telefone[15];
    char email[100];
} contacto;

typedef struct agenda agenda;

agenda *criarAgenda(void);
int inserirContacto(agenda *lista, const char *nome, const char *ddd,
                    const char *telefone, const char *email);
contacto *pesquisaContacto(agenda *lista, const char *nome,
                           const char *telefone);
int removerContacto(agenda *lista, const char *nome);
void listarContactos(agenda *lista);
void libertarAgenda(agenda *lista);

#endif