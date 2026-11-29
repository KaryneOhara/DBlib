//exemplo de implementação
#include <stdio.h>
#include "dblib.h"

struct Produto{
    int codigo;
    char nome[50];
    float preco;
};

int main() {

    struct DB* banco = db_open("produtos.dat", sizeof(struct Produto));

    if (banco == NULL) {
        printf("Erro ao abrir o banco de dados!\n");
        return 1;
    }

    printf("Banco de dados aberto com sucesso!\n");

    db_close(banco);

    return 0;
}