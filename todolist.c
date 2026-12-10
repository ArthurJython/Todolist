#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "todolist.h"

void limpar_agenda(const char *nome_arquivo);
int  carregar_ids(FILE* file, int ids[], int max_ids, int *ultimo_id);
int  id_existe(int ids[], int total, int procurado);
void modo_de_selecao(FILE* file);
void drenar_linha(void);
void ler_campo(const char* prompt, char* destino, size_t tam);
int  carregar_registros(const char* nome, Formulário* regs, int max);
void salvar_registros(const char* nome, Formulário* regs, int total);
void modificar_registro(const char* nome, int id_alvo);

void drenar_linha(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

void ler_campo(const char* prompt, char* destino, size_t tam) {
    while (1) {
        printf("%s\n", prompt);
        fflush(stdout);
        if (fgets(destino, (int)tam, stdin) == NULL) {
            destino[0] = '\0';
            return;
        }
        if (destino[strlen(destino) - 1] != '\n') {
            drenar_linha();
        }
        destino[strcspn(destino, "\n")] = '\0';
        if (destino[0] != '\0') return;
    }
}

int main(void) {    
    FILE* file = NULL;
    int run = 1;
    int n;
    char entrada[limite];
    char* fim;
    srand(time(NULL));
    while (run) {
        desenhar(options); 
        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            run = 0;
            break;
        }
        if (entrada[strlen(entrada) - 1] != '\n') drenar_linha();
        entrada[strcspn(entrada, "\n")] = '\0';
        if (entrada[0] == '\0') continue;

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
        if (!run) break;
    }
    return 0;
}

void limpar_agenda(const char *nome_arquivo) {
    FILE *f = fopen(nome_arquivo, "w");
    if (f != NULL) {
        fclose(f);
        printf("\nAgenda limpa com sucesso!\n\n");
    } else {
        printf("\nErro ao tentar limpar a agenda.\n\n");
    }
}

int carregar_ids(FILE* file, int ids[], int max_ids, int *ultimo_id) {
    char linha[limite];
    int total = 0;
    *ultimo_id = 0;
    rewind(file);
    while (fgets(linha, sizeof(linha), file) != NULL) {
        int id_atual;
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

void deletar_ids(const char *nome, int id_alvo) {
    char linha[limite];
    FILE *f    = fopen(nome, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!f || !temp) {
        printf("\nErro ao abrir a agenda\n\n");
        if (f) fclose(f);
        if (temp) fclose(temp);
        return;
    }

    int pulando = 0;
    while (fgets(linha, sizeof(linha), f) != NULL) {
        int id_atual;
        if (sscanf(linha, "ID: %d", &id_atual) == 1) {
            pulando = (id_atual == id_alvo);
            if (!pulando) fputs(linha, temp);
        } else {
            if (!pulando) fputs(linha, temp);
        }
    }

    fclose(f);
    fclose(temp);
    remove(nome);
    rename("temp.txt", nome);
}

int id_existe(int ids[], int total, int procurado) {
    for (int i = 0; i < total; i++) {
        if (ids[i] == procurado) return 1;
    }
    return 0;
}

/* Lê a agenda inteira para um array de Formulário. Ignora registros corrompidos. */
int carregar_registros(const char* nome, Formulário* regs, int max) {
    FILE* f = fopen(nome, "r");
    if (!f) return 0;

    int total = 0;
    char linha[limite];

    while (total < max && fgets(linha, sizeof(linha), f) != NULL) {
        int id_atual;
        if (sscanf(linha, "ID: %d", &id_atual) != 1) continue;

        memset(&regs[total], 0, sizeof(Formulário));
        snprintf(regs[total].id, limite, "%d", id_atual);

        if (fgets(linha, sizeof(linha), f) != NULL) {
            linha[strcspn(linha, "\n")] = '\0';
            sscanf(linha, "DATA DE ENTREGA: %[^\n]", regs[total].data);
        }
        if (fgets(linha, sizeof(linha), f) != NULL) {
            linha[strcspn(linha, "\n")] = '\0';
            sscanf(linha, "MOTIVO: %[^\n]", regs[total].motivo);
        }
        total++;
    }

    fclose(f);
    return total;
}

/* Reescreve a agenda inteira a partir do array. */
void salvar_registros(const char* nome, Formulário* regs, int total) {
    FILE* f = fopen(nome, "w");
    if (!f) {
        printf("\nErro ao salvar a agenda.\n\n");
        return;
    }
    for (int i = 0; i < total; i++) {
        fprintf(f,
            "ID: %s\n"
            "DATA DE ENTREGA: %s\n"
            "MOTIVO: %s\n",
            regs[i].id, regs[i].data, regs[i].motivo);
    }
    fclose(f);
}

void modificar_registro(const char* nome, int id_alvo) {
    Formulário regs[100];
    int total = carregar_registros(nome, regs, 100);

    int idx = -1;
    for (int i = 0; i < total; i++) {
        if (atoi(regs[i].id) == id_alvo) { idx = i; break; }
    }
    if (idx < 0) {
        printf("\nID %d nao encontrado.\n\n", id_alvo);
        return;
    }

    printf("\n--- Registro atual ---\n");
    printf("ID: %s\n", regs[idx].id);
    printf("DATA DE ENTREGA: %s\n", regs[idx].data);
    printf("MOTIVO: %s\n", regs[idx].motivo);
    printf("----------------------\n\n");

    char buf[32];
    ler_campo("O que modificar? (1=data, 2=motivo, 3=ambos)", buf, sizeof(buf));
    int campo = atoi(buf);
    if (campo < 1 || campo > 3) {
        printf("\nOpcao invalida.\n\n");
        return;
    }

    char input[limite];
    if (campo == 1 || campo == 3) {
        ler_campo("Nova data:", input, sizeof(input));
        strncpy(regs[idx].data, input, limite - 1);
        regs[idx].data[limite - 1] = '\0';
    }
    if (campo == 2 || campo == 3) {
        ler_campo("Novo motivo:", input, sizeof(input));
        strncpy(regs[idx].motivo, input, limite - 1);
        regs[idx].motivo[limite - 1] = '\0';
    }

    salvar_registros(nome, regs, total);
    printf("\nRegistro modificado com sucesso!\n\n");
}

void adicionar_registro(FILE* file, Formulário info, char* input, size_t tam) {
    int ids[100];
    int ultimo_id = 0;
    int total = carregar_ids(file, ids, 100, &ultimo_id);

    if (total >= 100) {
        printf("\nAgenda cheia! Todos os IDs de 1 a 100 ja foram usados.\n\n");
        return;
    }

    int num;
    do {
        num = (rand() % 100) + 1;
    } while (id_existe(ids, total, num));
    sprintf(info.id, "%d", num);

    ler_campo("Qual a data?", input, tam);
    strncpy(info.data, input, limite - 1);
    info.data[limite - 1] = '\0';

    ler_campo("Qual o motivo?", input, tam);
    strncpy(info.motivo, input, limite - 1);
    info.motivo[limite - 1] = '\0';

    fseek(file, 0, SEEK_END);
    fprintf(file,
        "ID: %s\n"
        "DATA DE ENTREGA: %s\n"
        "MOTIVO: %s\n",
        info.id, info.data, info.motivo);
    fflush(file);
    system("cls");
    printf("\nDados adicionados na agenda!\n\n");
    rewind(file);
}

void modo_de_selecao(FILE* file) {
    Formulário info = {0};
    file = fopen(agenda, "a+");
    if (file == NULL) {
        printf("\nErro ao abrir a agenda!\n\n");
        return;
    } 
    char input[limite];
    int rodando = 1;

    while (rodando) {
        desenhar(selecao);
        if (fgets(input, sizeof(input), stdin) == NULL) break;
        if (input[strlen(input) - 1] != '\n') drenar_linha();
        input[strcspn(input, "\n")] = '\0';
        if (input[0] == '\0') continue;

        if (strcmp(input, "/add") == 0) {
            system("cls");
            adicionar_registro(file, info, input, sizeof(input));
        }
        else if (strcmp(input, "/delete") == 0) {
            system("cls");
            char idbuf[32];
            ler_campo("Qual ID deletar?", idbuf, sizeof(idbuf));
            int id_alvo = atoi(idbuf);
            if (id_alvo > 0 && id_alvo < 101) {
                fclose(file);
                deletar_ids(agenda, id_alvo);
                file = fopen(agenda, "a+");
                if (!file) {
                    printf("\nErro ao reabrir a agenda!\n\n");
                    return;
                }
            } else {
                printf("\nID invalido.\n\n");
            }
        }
        else if (strcmp(input, "/modify") == 0) {
            system("cls");
            char idbuf[32];
            ler_campo("Qual ID modificar?", idbuf, sizeof(idbuf));
            int id_alvo = atoi(idbuf);
            if (id_alvo > 0 && id_alvo < 101) {
                fclose(file);
                modificar_registro(agenda, id_alvo);
                file = fopen(agenda, "a+");
                if (!file) {
                    printf("\nErro ao reabrir a agenda!\n\n");
                    return;
                }
            } else {
                printf("\nID invalido.\n\n");
            }
        }
        else if (strcmp(input, "/exit") == 0) {
            system("cls");
            rodando = 0;
        }
    }
    fclose(file);
}
