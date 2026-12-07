#ifndef todolist_h
#define todolist_h

const char* agenda = "Agenda.txt";

const char* options =
    "1 - Mostrar agenda\n"
    "2 - Editar agenda\n"
    "3 - Exclur agenda\n"
    "0 - Sair\n";
    
const char* selecao =
    "/create - Mostrar agenda\n"
    "/add - Adicionar um elemento na agenda\n"
    "/delete - Deletar um elemento na agenda\n"
    "/modify - Modificar um elemento na agenda\n"
    "/exit - Sair\n"
    ">> ";

#define limite 80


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

typedef struct {
    char data[limite];
    char motivo[limite];
} Formulário;

#endif