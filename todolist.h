#ifndef todolist_h
#define todolist_h

#define limite 80

typedef struct {
    char id[limite];
    char data[limite];
    char motivo[limite];
} Formulário;

const char* agenda = "Agenda.txt";

const char* options =
    "  Escolha um argumento:\n"
    "<| 1 - Mostrar agenda  \n"
    "<| 2 - Editar agenda   \n"
    "<| 3 - Excluir agenda  \n"
    "<| 0 - Sair            \n"
    ">> ";
    
const char* selecao =
    " Escolha um argumento\n"
    "> \033[1;33m/add\033[0m - Adicionar um elemento na agenda\n"
    "> \033[1;33m/delete\033[0m - Deletar um elemento na agenda\n"
    "> \033[1;33m/modify\033[0m - Modificar um elemento na agenda\n"
    "> \033[1;31m/exit\033[0m - Sair\n"
    ">> ";


void desenhar(const char* options) {
    printf("%s", options);
}

void mostrar_agenda(const char* agenda, FILE* file) {
    file = fopen(agenda, "r");
    char linhas[256];
    while (fgets(linhas, sizeof(linhas), file) != NULL) {
        printf("%s", linhas);
    }
    printf("\n");
    fclose(file);
}

#endif