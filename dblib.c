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

int table_create(DB* db, char* table_name, DBField fields[], int field_count) {
    DBTable* table;
    char filename[MAX_NAME * 2 + 10];
    FILE* file;

    if (db == NULL || table_name == NULL || fields == NULL) {
        return 0;
    }

    if (db->table_count >= MAX_TABLES || field_count < 1 || field_count > MAX_FIELDS) {
        return 0;
    }

    if (strlen(table_name) >= MAX_NAME || find_table(db, table_name) != -1) {
        return 0;
    }

    // enedereço da posicao no banco onde a nova tabela será armazenada
    table = &db->tables[db->table_count];
    strcpy(table->name, table_name);
    table->field_count = field_count;

    for (int i = 0; i < field_count; i++) {
        table->fields[i] = fields[i];
    }

    get_table_filename(db, table_name, filename);
    file = fopen(filename, "wb");

    if (file == NULL) {
        return 0;
    }

    fclose(file);
    db->table_count++;

    return save_db(db);
}

int table_drop(DB* db, char* table_name) {
    int position;
    char filename[MAX_NAME * 2 + 10];

    if (db == NULL || table_name == NULL) {
        return 0;
    }

    position = find_table(db, table_name);
    if (position == -1) {
        return 0;
    }

    get_table_filename(db, table_name, filename);
    remove(filename);

    for (int i = position; i < db->table_count - 1; i++) {
        db->tables[i] = db->tables[i + 1];
    }

    db->table_count--;
    return save_db(db);
}

void table_list(DB* db) {
    if (db == NULL) {
        return;
    }

    printf("Tabelas do banco %s:\n", db->name);

    for (int i = 0; i < db->table_count; i++) {
        printf("%s\n", db->tables[i].name);
    }
}

// nome e tipo das colunas de uma tabela
void table_describe(DB* db, char* table_name) {
    int position;

    if (db == NULL || table_name == NULL) {
        return;
    }

    position = find_table(db, table_name);
    if (position == -1) {
        printf("Tabela nao encontrada.\n");
        return;
    }

    printf("Colunas da tabela %s:\n", table_name);

    for (int i = 0; i < db->tables[position].field_count; i++) {
        printf("%s - ", db->tables[position].fields[i].name);

        switch (db->tables[position].fields[i].type) {
            case DB_INT: printf("INT\n"); break;
            case DB_FLOAT: printf("FLOAT\n"); break;
            case DB_DOUBLE: printf("DOUBLE\n"); break;
            case DB_STRING: printf("STRING\n"); break;
            case DB_CHAR: printf("CHAR\n"); break;
            default: printf("TIPO DESCONHECIDO\n");
        } // o switch nao compara strings, mas nesse caso o type é um enum.
    }
}

int table_insert(DB* db, char* table_name, char* values[]) {
    int position;
    char filename[MAX_NAME * 2 + 10];
    FILE* file;
    DBRecord record;

    if (db == NULL || table_name == NULL || values == NULL) {
        return 0;
    }

    position = find_table(db, table_name);
    if (position == -1) {
        return 0;
    }

    for (int i = 0; i < db->tables[position].field_count; i++) {
        if (values[i] == NULL || strlen(values[i]) >= MAX_VALUE) {
            return 0;
        }
        strcpy(record.values[i], values[i]);
    }

    get_table_filename(db, table_name, filename);
    file = fopen(filename, "ab"); // adiciona o registro ao final do arquivo

    if (file == NULL) {
        return 0;
    }

    fwrite(&record, sizeof(DBRecord), 1, file);
    fclose(file);
    return 1;
}

void table_select(DB* db, char* table_name) {
    int position;
    char filename[MAX_NAME * 2 + 10];
    FILE* file;
    DBRecord record;

    if (db == NULL || table_name == NULL) {
        return;
    }

    position = find_table(db, table_name);
    if (position == -1) {
        printf("Tabela nao encontrada.\n");
        return;
    }

    get_table_filename(db, table_name, filename);
    file = fopen(filename, "rb");

    if (file == NULL) {
        printf("Nao foi possivel abrir a tabela.\n");
        return;
    }

    for (int i = 0; i < db->tables[position].field_count; i++) {
        printf("%-15s", db->tables[position].fields[i].name);
    }
    printf("\n");

    while (fread(&record, sizeof(DBRecord), 1, file) == 1) {
        for (int i = 0; i < db->tables[position].field_count; i++) {
            printf("%-15s", record.values[i]);
        }
        printf("\n");
    }

    fclose(file);
}

void table_select_where(DB* db, char* table_name, char* field_name, char* value) {
    int position;
    int field_position = -1;
    char filename[MAX_NAME * 2 + 10];
    FILE* file;
    DBRecord record;

    if (db == NULL || table_name == NULL || field_name == NULL || value == NULL) {
        return;
    }

    position = find_table(db, table_name);
    if (position == -1) {
        printf("Tabela nao encontrada.\n");
        return;
    }

    for (int i = 0; i < db->tables[position].field_count; i++) {
        if (strcmp(db->tables[position].fields[i].name, field_name) == 0) {
            field_position = i;
        }
    }

    if (field_position == -1) {
        printf("Coluna nao encontrada.\n");
        return;
    }

    get_table_filename(db, table_name, filename);
    file = fopen(filename, "rb");

    if (file == NULL) {
        return;
    }

    for (int i = 0; i < db->tables[position].field_count; i++) {
        printf("%-15s", db->tables[position].fields[i].name);
    }
    printf("\n");

    while (fread(&record, sizeof(DBRecord), 1, file) == 1) {
        if (strcmp(record.values[field_position], value) == 0) {
            for (int i = 0; i < db->tables[position].field_count; i++) {
                printf("%-15s", record.values[i]);
            }
            printf("\n");
        }
    }

    fclose(file);
}
