#include "dblib.h"

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    FILE* file;
    size_t record_size;
}DB;

DB* db_open(char* filename, size_t record_size) {

    if (filename == NULL || record_size == 0) {
        return NULL;
    }

    DB* db = malloc(sizeof(DB));

    if (db == NULL) {
        return NULL;
    }

    db->file = fopen(filename, "rb+"); //tentando abrir um arquivo existente (rb+ leitura e escrita em arquivo binario existente)

    if (db->file == NULL) { //caso não exista ainda, abre um novo
        db->file = fopen(filename, "wb+"); //wb+ leitura e escrita em novo arquivo binario
    }

    if (db->file == NULL) {
        free(db);
        return NULL;
    }

    db->record_size = record_size;

    return db;
}

void db_close(DB* db) {

    if (db == NULL) {
        return;
    }

    fclose(db->file);

    free(db); //liberando a memória alocada para a estrutura
}

//db_insert(DB* db, ){}

//db_get(DB* db,){}

//db_update(DB* db,){}