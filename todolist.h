#ifndef todolist_h
#define todolist_h

const char* options =
    "1 - Mostrar agenda\n"
    "2 - Editar agenda\n"
    "3 - Exclur agenda\n"
    "0 - Sair\n";

#define limite 80

void draw(const char* options) {
    printf("%s", options);
}

typedef struct {
    char data[limite];
    char motivo[limite];
} Formulário;

#endif