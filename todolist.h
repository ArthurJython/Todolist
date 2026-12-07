#ifndef todolist_h
#define todolist_h

#define limite 80

void draw(const char* options) {
    printf("%s", options);
}

typedef struct {
    char data[limite];
    char motivo[limite];
} Formulário;

#endif