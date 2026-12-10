#ifndef todolist_h
#define todolist_h

#include <stdio.h>

#define limite 256

typedef struct {
    char id[limite];
    char data[limite];
    char motivo[limite];
} Formulário;

static const char* agenda = "Agenda.txt";

static const char* options =
    "  Escolha um argumento:\n"
    "<| 1 - Mostrar agenda  \n"
    "<| 2 - Editar agenda   \n"
    "<| 3 - Excluir agenda  \n"
    "<| 0 - Sair            \n"
    ">> ";

static const char* selecao =
    " Escolha um argumento\n"
    "> \033[1;33m/add\033[0m - Adicionar um elemento na agenda\n"
    "> \033[1;33m/delete\033[0m - Deletar um elemento na agenda\n"
    "> \033[1;33m/modify\033[0m - Modificar um elemento na agenda\n"
    "> \033[1;31m/exit\033[0m - Sair\n"
    ">> ";

static void desenhar(const char* texto) {
    printf("%s", texto);
    fflush(stdout);
}

static void mostrar_agenda(const char* nome, FILE* file) {
    (void)file;
    FILE* f = fopen(nome, "r");
    if (!f) {
        printf("\nAgenda vazia ou inexistente.\n\n");
        return;
    }
    char linha[limite];
    while (fgets(linha, sizeof(linha), f) != NULL) {
        printf("%s", linha);
    }
    printf("\n");
    fclose(f);
}

#endif