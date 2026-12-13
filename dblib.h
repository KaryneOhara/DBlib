#ifndef DBLIB_H
#define DBLIB_H

#include <stdio.h>

#define MAX_TABLES 20
#define MAX_FIELDS 10
#define MAX_NAME 50
#define MAX_VALUE 100

typedef enum DBType {
    DB_INT,
    DB_FLOAT,
    DB_DOUBLE,
    DB_STRING,
    DB_CHAR
} DBType;

typedef struct {
    char name[MAX_NAME];
    DBType type;
} DBField;

typedef struct {
    char name[MAX_NAME];
    DBField fields[MAX_FIELDS];
    int field_count;
} DBTable;

typedef struct {
    char name[MAX_NAME];
    DBTable tables[MAX_TABLES];
    int table_count;
} DB;

/* Banco de dados */
DB* db_create(char* filename);
DB* db_open(char* filename);
void db_close(DB* db);
int db_delete(char* filename);

/* Tabelas */
int table_create(DB* db, char* table_name, DBField fields[], int field_count);
int table_drop(DB* db, char* table_name);
void table_list(DB* db);
void table_describe(DB* db, char* table_name);

/* Registros e consultas */
int table_insert(DB* db, char* table_name, char* values[]);
void table_select(DB* db, char* table_name);
void table_select_where(DB* db, char* table_name, char* field_name, char* value);

#endif
