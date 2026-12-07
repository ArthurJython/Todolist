#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define limite 80

typedef struct {
    char data[limite];
    char motivo[limite];
} Formulário;

void draw(const char* options) {
    printf("%s", options);
}

int main(void) {
    const char* options =
        "1 - Mostrar agenda\n"
        "2 - Editar agenda\n"
        "3 - Exclur agenda\n"
        "0 - Sair\n";
    int run = 1;
    int n;
    char entrada[limite/8];
    
    while (run) {
        printf("Escolha uma opcao:\n");
        draw(options); 
        fgets(entrada, sizeof(entrada), stdin);
        n = atoi(entrada);
        if (n == 0) {
            run = 0;
        }
        if (!run) {
            system("cls");
            break;
        }
        else 
            system("cls");
            printf("Comando invalido :/\n");
            continue;
    }
    /* Formulário Form;
    printf("Qual a data do agendamento?\n");
    fgets(Form.data, sizeof(Form.data), stdin);
    printf("Qual o motivo do agendamento?\n");
    fgets(Form.motivo, sizeof(Form.motivo), stdin);
    char info[limite*2];
    sprintf(info, "%s%s", Form.data, Form.motivo);
    FILE* file;
    file = fopen("Agenda.txt", "w");
    fputs(info, file);
    fclose(file); */
    return 0;
}