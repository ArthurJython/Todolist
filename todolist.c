#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "todolist.h"

void modo_de_selecao(void) {
    char input[limite];
    desenhar(selecao);
    fgets(input, sizeof(input), stdin);
}

int main(void) {
    int run = 1;
    int n;
    char entrada[limite];
    char* fim;
    FILE* file;
    
    while (run) {
        printf("Escolha uma opcao:\n");
        desenhar(options); 
        fgets(entrada, sizeof(entrada), stdin);
        
        // strtol() lê uma string e mostra se tem números ou não.
        n = (int) strtol(entrada, &fim, 10);   
        
        if (fim == entrada)
            n = -1;
        switch(n) {
            case -1:
                system("cls");
                printf("Escolha invalida :/\n");
                break;
            case 0:
                run = 0;
                break;
            case 1:
                system("cls");
                mostrar_agenda("Agenda.txt", file);
                break;
            case 2:
                modo_de_selecao();
                break;
            case 3:
                run = 0;
                break;
        }
        if (!run) {
            system("cls");
            break;
        }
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