#ifndef AGENDA_H
#define AGENDA_H

typedef struct contacto {
    char nome[50];
    char ddd[5];
    char telefone[15];
    char email[100];
} contacto;

typedef struct agenda agenda;

agenda* criarAgenda();
int inserirContacto(agenda* lista, char* nome, char* ddd, char* telefone, char* email);
contacto* pesquisaContacto(agenda* lista, char* nome, char* telefone);
int removerContacto(agenda* lista, char* nome);
void listarContactos(agenda* lista);
void libertarAgenda(agenda* lista);

#endif