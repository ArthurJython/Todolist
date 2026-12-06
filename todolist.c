#include <stdio.h>
#include <string.h>

typedef struct {
    char* data;
    char* motivo;
} Formulário;

int main(void) {
    Formulário Form;
    Form.data = "1/1/2026";
    Form.motivo = "Porque eu quero!";
    
    printf("%s, %s", Form.data, Form.motivo);
    return 0;
}