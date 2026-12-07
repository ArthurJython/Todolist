
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define limite 80

typedef struct {
    char data[limite];
    char motivo[limite];
} Formulário;

int main(void) {
    Formulário Form;
    printf("Qual a data do agendamento?\n");
    fgets(Form.data, sizeof(Form.data), stdin);
    printf("Qual o motivo do agendamento?\n");
    fgets(Form.motivo, sizeof(Form.motivo), stdin);
    char info[limite*2];
    sprintf(info, "%s%s", Form.data, Form.motivo);
    FILE* file;
    file = fopen("Agenda.txt", "w");
    fputs(info, file);
    fclose(file);
    return 0;
}