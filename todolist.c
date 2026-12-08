#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "todolist.h"

void limpar_agenda(const char *nome_arquivo);

int carregar_ids(FILE* file, int ids[], int max_ids, int *ultimo_id);

int id_existe(int ids[], int total, int procurado);

void modo_de_selecao(FILE* file);

int main(void) {    
    FILE* file;
    int run = 1;
    int n;
    char entrada[limite];
    char* fim;
    srand(time(NULL));
    while (run) {
        desenhar(options); 
        fgets(entrada, sizeof(entrada), stdin);
        
        // strtol() lê uma string e mostra se tem números ou não.
        n = (int) strtol(entrada, &fim, 10);   
        
        if (fim == entrada)
            n = -1;
            
        switch(n) {
            case -1:
                system("cls");
                printf("\nEscolha invalida :/\n\n");
                break;
            case 0:
                run = 0;
                break;
            case 1:
                system("cls");
                mostrar_agenda("Agenda.txt", file);
                break;
            case 2:
                system("cls");
                modo_de_selecao(file);
                break;
            case 3:
                system("cls");
                limpar_agenda("Agenda.txt");
                break;
        }
        if (!run) {
            break;
        }
    }
    return 0;
}

void limpar_agenda(const char *nome_arquivo) {
    FILE *f = fopen(nome_arquivo, "w"); // Abre zerando o conteúdo
    if (f != NULL) {
        fclose(f); // Fecha imediatamente, deixando o arquivo vazio
        printf("\nAgenda limpa com sucesso!\n\n");
    } else {
        printf("\nErro ao tentar limpar a agenda.\n\n");
    }
}

int carregar_ids(FILE* file, int ids[], int max_ids, int *ultimo_id) {
    char linha[256];
    int total = 0;
    *ultimo_id = 0;
    
    rewind(file);
    
    while (fgets(linha, sizeof(linha), file) != NULL) {
        int id_atual;
        // sscanf procura o texto "ID: " seguido de um inteiro (%d) dentro de 'linha'
        if (sscanf(linha, "ID: %d", &id_atual) == 1) {
            if (total < max_ids) {
                ids[total] = id_atual;
                total++;
            }
            *ultimo_id = id_atual;
        }
    }
    return total;
}

int id_existe(int ids[], int total, int procurado) {
    for (int i = 0; i < total; i++) {
        if (ids[i] == procurado) {
            return 1;
        }
    }
    return 0;
}

void modo_de_selecao(FILE* file) {
    Formulário info;
    file = fopen(agenda, "a+");
    if (file == NULL) {
        printf("\nErro ao abrir a agenda!\n\n");
        return;
    } 
    char input[limite];
    int rodando = 1;
    while(rodando) {
        desenhar(selecao);
        fgets(input, sizeof(input), stdin);
        if (input && strncmp(input, "/add", 4) == 0) {
            system("cls");
            int ids[100];
            int ultimo_id = 0;
            int total = carregar_ids(file, ids, 100, &ultimo_id);

            if (total >= 100) {
                printf("\nAgenda cheia! Todos os IDs de 1 a 100 ja foram usados.\n\n");
                break;
            }

            int num;
            do {
                num = (rand() % 100) + 1;
            } while (id_existe(ids, total, num)); // Sorteia de novo se já existir
            
            sprintf(info.id, "%d", num);
            printf("Qual a data?\n");
            fgets(input, sizeof(input), stdin);
            strcpy(info.data, input);
            printf("Qual o motivo?\n");
            fgets(input, sizeof(input), stdin);
            strcpy(info.motivo, input);
            fseek(file, 0, SEEK_END); 
            fprintf(file, 
                    "ID: %s\n"
                    "DATA DE ENTREGA: %s"
                    "MOTIVO: %s",
                    info.id, info.data, info.motivo);
            system("cls");
            printf("\nDados adicionados na agenda!\n\n");
            rewind(file);;
        }
        else if (input && strncmp(input, "/exit", 5) == 0) { 
            system("cls");
            rodando = 0;
            // Volta para o menu principal 
        }
    }
    fclose(file);
}
