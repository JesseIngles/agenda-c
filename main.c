#include <stdio.h>
#include <locale.h>
#include <string.h>
#include "agenda.h"

static int lerLinha(const char *mensagem, char *texto, size_t capacidade) {
    char *quebra;
    int caractere;

    printf("%s", mensagem);
    if (fgets(texto, (int)capacidade, stdin) == NULL) {
        return 0;
    }

    quebra = strchr(texto, '\n');
    if (quebra != NULL) {
        *quebra = '\0';
    } else if (!feof(stdin)) {
        caractere = getchar();
        if (caractere != '\n' && caractere != EOF) {
            while (caractere != '\n' && caractere != EOF) {
                caractere = getchar();
            }
            printf("Entrada demasiado longa. Tente novamente.\n");
            return -1;
        }
    }

    quebra = strchr(texto, '\r');
    if (quebra != NULL) {
        *quebra = '\0';
    }
    return 1;
}

static int lerCampo(const char *mensagem, char *texto, size_t capacidade,
                    int obrigatorio) {
    for (;;) {
        int resultado = lerLinha(mensagem, texto, capacidade);

        if (resultado == 0) {
            return resultado;
        }
        if (resultado < 0) {
            continue;
        }
        if (obrigatorio && texto[0] == '\0') {
            printf("Este campo e obrigatorio.\n");
            continue;
        }

        return 1;
    }
}

static int adicionarContacto(agenda *lista) {
    char nome[sizeof(((contacto *)0)->nome)];
    char ddd[sizeof(((contacto *)0)->ddd)];
    char telefone[sizeof(((contacto *)0)->telefone)];
    char email[sizeof(((contacto *)0)->email)];

    if (lerCampo("Nome: ", nome, sizeof(nome), 1) == 0 ||
        lerCampo("DDD: ", ddd, sizeof(ddd), 0) == 0 ||
        lerCampo("Telefone: ", telefone, sizeof(telefone), 1) == 0 ||
        lerCampo("Email: ", email, sizeof(email), 0) == 0) {
        return 0;
    }

    if (inserirContacto(lista, nome, ddd, telefone, email) == 0) {
        printf("Contacto inserido com sucesso.\n");
    } else {
        printf("Contacto nao inserido: nome/telefone duplicado ou dados invalidos.\n");
    }
    return 1;
}

static int pesquisarContacto(agenda *lista) {
    char nome[sizeof(((contacto *)0)->nome)] = "";
    char telefone[sizeof(((contacto *)0)->telefone)] = "";
    contacto *encontrado;
    int opcaoPesquisa;
    int resultado;
    int caractere;

    printf("\nPesquisar por:\n1. Nome\n2. Telefone\n");
    printf("Opcao: ");
    resultado = scanf("%d", &opcaoPesquisa);
    do {
        caractere = getchar();
    } while (caractere != '\n' && caractere != EOF);

    if (resultado == EOF) {
        return 0;
    }
    if (resultado != 1) {
        printf("Opcao invalida.\n");
        return caractere != EOF;
    }
    if (opcaoPesquisa != 1 && opcaoPesquisa != 2) {
        printf("Opcao invalida. Escolha 1 ou 2.\n");
        return 1;
    }

    if (opcaoPesquisa == 1) {
        resultado = lerCampo("Nome: ", nome, sizeof(nome), 1);
    } else {
        resultado = lerCampo("Telefone: ", telefone, sizeof(telefone), 1);
    }
    if (resultado == 0) {
        return 0;
    }

    encontrado = pesquisaContacto(lista, nome, telefone);
    if (encontrado == NULL) {
        printf("Contacto nao encontrado.\n");
    } else {
        printf("\nContacto encontrado:\n");
        printf("Nome: %s\nDDD: %s\nTelefone: %s\nEmail: %s\n",
               encontrado->nome, encontrado->ddd,
               encontrado->telefone, encontrado->email);
    }
    return 1;
}

static int removerContactoMenu(agenda *lista) {
    char nome[sizeof(((contacto *)0)->nome)];
    int resultado = lerCampo("Nome do contacto a remover: ",
                             nome, sizeof(nome), 1);

    if (resultado == 0) {
        return 0;
    }
    if (removerContacto(lista, nome) == 0) {
        printf("Contacto removido com sucesso.\n");
    } else {
        printf("Contacto nao encontrado.\n");
    }
    return 1;
}

int main(void) {
    setlocale(LC_ALL, "");
    agenda *lista = criarAgenda();
    int opcao;
    int continuar = 1;
    int resultadoLeitura;
    int caractere;

    if (lista == NULL) {
        fprintf(stderr, "Não foi possivel criar a agenda.\n");
        return 1;
    }

    while (continuar) {
        printf("\n=== Agenda de contactos ===\n");
        printf("1. Inserir contacto\n");
        printf("2. Pesquisar contacto\n");
        printf("3. Remover contacto\n");
        printf("4. Listar contactos\n");
        printf("0. Sair\n");

        printf("Opcao: ");
        resultadoLeitura = scanf("%d", &opcao);
        do {
            caractere = getchar();
        } while (caractere != '\n' && caractere != EOF);

        if (resultadoLeitura == EOF) {
            break;
        }
        if (resultadoLeitura != 1) {
            printf("Opcao invalida. Introduza um numero de 0 a 4.\n");
            if (caractere == EOF) {
                break;
            }
            continue;
        }
        if (opcao < 0 || opcao > 4) {
            printf("Opcao invalida. Escolha uma opcao de 0 a 4.\n");
            continue;
        }

        if (opcao == 0) {
            break;
        }

        switch (opcao) {
        case 1:
            continuar = adicionarContacto(lista);
            break;
        case 2:
            continuar = pesquisarContacto(lista);
            break;
        case 3:
            continuar = removerContactoMenu(lista);
            break;
        case 4:
            listarContactos(lista);
            break;
        default:
            printf("Opcao invalida. Escolha uma opcao do menu.\n");
            break;
        }
    }

    libertarAgenda(lista);
    printf("Agenda encerrada.\n");
    return 0;
}
