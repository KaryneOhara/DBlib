#include "dblib.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Cada registro guarda os valores como texto.
   O tipo de cada coluna fica guardado na estrutura DBField.
   Quantos valores um registro pode guardar e o tamanho máximo de cada valor. */
typedef struct {
    char values[MAX_FIELDS][MAX_VALUE];
} DBRecord;

void get_table_filename(DB* db, char* table_name, char* filename) {
    // o resultado é escrito dentro de uma variável
    sprintf(filename, "%s_%s.dat", db->name, table_name);
}

// salvar informacoes do banco em arqiuvo.
int save_db(DB* db) {
    char filename[MAX_NAME + 10]; // +10 para reservar espaço do complemento do arquivo (.db)
    FILE* file;

    sprintf(filename, "%s.db", db->name);
    file = fopen(filename, "wb"); // wb escreve arquivo binário (e apafga o conteudo anterior).

    if (file == NULL) {
        return 0;
    }

    fwrite(db, sizeof(DB), 1, file); // dados, tamanho, quantidade e arquivo.
    fclose(file);
    return 1;
}

int find_table(DB* db, char* table_name) {
    for (int i = 0; i < db->table_count; i++) {
        if (strcmp(db->tables[i].name, table_name) == 0) {
            return i;
        }
    }

    return -1;
}

DB* db_create(char* filename) {
    DB* db;
    char db_filename[MAX_NAME + 10];
    FILE* file;

    if (filename == NULL || strlen(filename) >= MAX_NAME) {
        return NULL;
    }

    sprintf(db_filename, "%s.db", filename);

    file = fopen(db_filename, "rb"); // tenta abrir um arquivo já existente
    // se o arquivo for aberto, é pq já existe um banco de dados com esse nome, então o banco não será criado
    if (file != NULL) {
        fclose(file);
        return NULL;
    }

    db = malloc(sizeof(DB));
    if (db == NULL) {
        return NULL;
    }

    strcpy(db->name, filename);
    db->table_count = 0;
    // se o salvamento falhou
    if (!save_db(db)) {
        free(db);
        return NULL;
    }

    return db;
}

DB* db_open(char* filename) {
    DB* db;
    char db_filename[MAX_NAME + 10];
    FILE* file;

    if (filename == NULL || strlen(filename) >= MAX_NAME) {
        return NULL;
    }

    sprintf(db_filename, "%s.db", filename);
    file = fopen(db_filename, "rb");

    if (file == NULL) {
        return NULL;
    }

    db = malloc(sizeof(DB));
    if (db == NULL) {
        fclose(file);
        return NULL;
    }
    // se nao conseguir ler
    if (fread(db, sizeof(DB), 1, file) != 1) { //(destino, tamanho, qntd., arquivo)
        fclose(file);
        free(db);
        return NULL;
    }

    fclose(file);
    return db;
}

// salva o banco e libera a memória. 
// não precisa fechar o arquivo do banco pq ele já é aberto e fechado dentro de cada função.
void db_close(DB* db) {
    if (db == NULL) {
        return;
    }

    save_db(db);
    free(db);
}

/*cada tabela tem um arquivo .dat. para excluir o banco
precisa remover os arquivos de cada tabela, depois o arquivo do banco*/
int db_delete(char* filename) {
    DB* db = db_open(filename);
    // nome do arquivo da tabela e do banco
    char table_filename[MAX_NAME * 2 + 10];
    char db_filename[MAX_NAME + 10];

    if (db == NULL) {
        return 0;
    }

    for (int i = 0; i < db->table_count; i++) {
        get_table_filename(db, db->tables[i].name, table_filename);
        remove(table_filename);
    }

    free(db);
    sprintf(db_filename, "%s.db", filename);

    // se houver erro na remocao
    if (remove(db_filename) != 0) {
        return 0;
    }

    return 1;
}