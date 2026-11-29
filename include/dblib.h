#ifndef DBLIB_H
#define DBLIB_H

#include <stdio.h>
#include <stdlib.h>

typedef struct DB DB;


DB* db_open(char* filename, size_t record_size);

void db_close(DB* db);

#endif
