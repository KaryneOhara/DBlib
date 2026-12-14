/**
 * @file dblib.h
 * @brief Declarações da biblioteca DBLib.
 *
 * Este arquivo contém as constantes, estruturas, tipos de dados
 * e protótipos das funções disponibilizadas pela biblioteca.
 *
 * A DBLib permite criar e gerenciar bancos de dados simples,
 * organizados em tabelas e registros.
 *
 * @author Karyne Ohara
 * @version 1.0
 */

#ifndef DBLIB_H
#define DBLIB_H

#include <stdio.h>

/**
 * @def MAX_TABLES
 * @brief Quantidade máxima de tabelas permitidas em um banco.
 */
#define MAX_TABLES 20

/**
 * @def MAX_FIELDS
 * @brief Quantidade máxima de campos permitidos em uma tabela.
 */
#define MAX_FIELDS 10

/**
 * @def MAX_NAME
 * @brief Tamanho máximo reservado para nomes.
 *
 * Como uma posição é utilizada pelo caractere terminador '\0',
 * cada nome pode possuir até 49 caracteres úteis.
 */
#define MAX_NAME 50

/**
 * @def MAX_VALUE
 * @brief Tamanho máximo reservado para os valores dos registros.
 *
 * Como uma posição é utilizada pelo caractere terminador '\0',
 * cada valor pode possuir até 99 caracteres úteis.
 */
#define MAX_VALUE 100

/**
 * @brief Tipos de dados disponíveis para os campos das tabelas.
 *
 * Os tipos são utilizados para descrever a estrutura das tabelas.
 * Nesta versão, os valores dos registros são armazenados como texto,
 * sem conversão ou validação automática de acordo com o tipo.
 */
typedef enum DBType {
    DB_INT,     /**< Representa um número inteiro. */
    DB_FLOAT,   /**< Representa um número decimal do tipo float. */
    DB_DOUBLE,  /**< Representa um número decimal do tipo double. */
    DB_STRING,  /**< Representa uma sequência de caracteres. */
    DB_CHAR     /**< Representa um caractere. */
} DBType;

/**
 * @brief Representa um campo de uma tabela.
 *
 * Cada campo possui um nome e um tipo de dado.
 */
typedef struct {
    char name[MAX_NAME]; /**< Nome do campo. */
    DBType type;         /**< Tipo de dado do campo. */
} DBField;

/**
 * @brief Representa uma tabela do banco de dados.
 *
 * Armazena o nome da tabela, seus campos e a quantidade
 * de campos cadastrados.
 */
typedef struct {
    char name[MAX_NAME];       /**< Nome da tabela. */
    DBField fields[MAX_FIELDS];/**< Vetor com os campos da tabela. */
    int field_count;           /**< Quantidade de campos cadastrados. */
} DBTable;

/**
 * @brief Representa um banco de dados.
 *
 * Armazena o nome do banco, suas tabelas e a quantidade
 * de tabelas cadastradas.
 */
typedef struct {
    char name[MAX_NAME];         /**< Nome do banco de dados. */
    DBTable tables[MAX_TABLES];  /**< Vetor com as tabelas do banco. */
    int table_count;             /**< Quantidade de tabelas cadastradas. */
} DB;

/**
 * @brief Cria um novo banco de dados.
 *
 * Cria um arquivo com extensão .db para armazenar os metadados
 * do banco e aloca memória para sua estrutura.
 *
 * @param filename Nome utilizado para identificar o banco.
 *
 * @return Ponteiro para o banco criado.
 * @return NULL caso o nome seja inválido, o banco já exista
 * ou ocorra algum erro durante a criação.
 *
 * @note O nome pode possuir até 49 caracteres.
 */
DB* db_create(char* filename);

/**
 * @brief Abre um banco de dados existente.
 *
 * Lê os metadados armazenados no arquivo .db e carrega
 * as informações para a memória.
 *
 * @param filename Nome do banco que será aberto.
 *
 * @return Ponteiro para o banco aberto.
 * @return NULL caso o arquivo não exista ou ocorra algum erro.
 */
DB* db_open(char* filename);

/**
 * @brief Fecha um banco de dados.
 *
 * Salva os metadados do banco no arquivo .db e libera
 * a memória utilizada pela estrutura.
 *
 * @param db Ponteiro para o banco que será fechado.
 *
 * @note Depois de chamar esta função, o ponteiro não deve
 * ser utilizado novamente.
 */
void db_close(DB* db);

/**
 * @brief Exclui um banco de dados e os arquivos de suas tabelas.
 *
 * Abre o banco para identificar as tabelas cadastradas,
 * remove os arquivos .dat correspondentes e, em seguida,
 * remove o arquivo .db.
 *
 * @param filename Nome do banco que será excluído.
 *
 * @return 1 se o arquivo do banco for removido com sucesso.
 * @return 0 caso o banco não exista ou ocorra algum erro.
 *
 * @warning Feche o banco com db_close() antes de chamar
 * esta função. Ela abre novamente o arquivo do banco
 * para identificar os arquivos das tabelas.
 */
int db_delete(char* filename);

/**
 * @brief Cria uma nova tabela no banco de dados.
 *
 * Cadastra o nome e os campos da tabela nos metadados
 * do banco e cria um arquivo .dat para armazenar os registros.
 *
 * @param db Ponteiro para o banco de dados.
 * @param table_name Nome da tabela que será criada.
 * @param fields Vetor contendo os campos da tabela.
 * @param field_count Quantidade de campos da tabela.
 *
 * @return 1 se a tabela for criada com sucesso.
 * @return 0 caso ocorra algum erro ou algum limite seja ultrapassado.
 *
 * @note Cada tabela pode possuir de 1 a MAX_FIELDS campos.
 * @note Um banco pode possuir até MAX_TABLES tabelas.
 */
int table_create(DB* db, char* table_name, DBField fields[], int field_count);

/**
 * @brief Exclui uma tabela do banco de dados.
 *
 * Remove o arquivo .dat da tabela e retira seus dados
 * dos metadados do banco.
 *
 * @param db Ponteiro para o banco de dados.
 * @param table_name Nome da tabela que será excluída.
 *
 * @return 1 se a operação for realizada com sucesso.
 * @return 0 caso a tabela não exista ou ocorra algum erro.
 */
int table_drop(DB* db, char* table_name);

/**
 * @brief Exibe as tabelas cadastradas no banco.
 *
 * Imprime no terminal o nome de cada tabela existente.
 *
 * @param db Ponteiro para o banco de dados.
 *
 * @note Esta função não retorna valores. O resultado
 * é apresentado diretamente no terminal.
 */
void table_list(DB* db);

/**
 * @brief Exibe a estrutura de uma tabela.
 *
 * Imprime no terminal o nome de cada campo e seu respectivo
 * tipo de dado.
 *
 * @param db Ponteiro para o banco de dados.
 * @param table_name Nome da tabela que será descrita.
 *
 * @note Esta função não retorna valores. O resultado
 * é apresentado diretamente no terminal.
 */
void table_describe(DB* db, char* table_name);

/**
 * @brief Insere um registro em uma tabela.
 *
 * Recebe um vetor de valores e grava um novo registro
 * no arquivo .dat correspondente à tabela.
 *
 * Os valores devem ser enviados como strings e seguir
 * a mesma ordem dos campos cadastrados na tabela.
 *
 * @param db Ponteiro para o banco de dados.
 * @param table_name Nome da tabela que receberá o registro.
 * @param values Vetor contendo os valores do registro.
 *
 * @return 1 se o registro for inserido com sucesso.
 * @return 0 caso a tabela não exista, algum valor seja inválido
 * ou ocorra algum erro durante a gravação.
 *
 * @note Cada valor pode possuir até 99 caracteres úteis.
 * @note A quantidade de valores deve corresponder à quantidade
 * de campos cadastrados na tabela.
 * @note Os valores são armazenados como texto, mesmo quando
 * o campo possui tipo DB_INT, DB_FLOAT ou outro tipo.
 */
int table_insert(DB* db, char* table_name, char* values[]);

/**
 * @brief Exibe todos os registros de uma tabela.
 *
 * Lê os registros armazenados no arquivo .dat e imprime
 * seus valores no terminal, organizados de acordo com
 * os campos da tabela.
 *
 * @param db Ponteiro para o banco de dados.
 * @param table_name Nome da tabela consultada.
 *
 * @note Esta função não retorna valores. Os registros
 * são apresentados diretamente no terminal.
 */
void table_select(DB* db, char* table_name);

/**
 * @brief Consulta registros utilizando uma condição.
 *
 * Procura um campo pelo nome informado e exibe somente
 * os registros cujo valor nesse campo seja igual ao valor
 * fornecido.
 *
 * A comparação é realizada como texto, utilizando igualdade.
 *
 * @param db Ponteiro para o banco de dados.
 * @param table_name Nome da tabela consultada.
 * @param field_name Nome do campo utilizado na condição.
 * @param value Valor que será procurado no campo.
 *
 * @note Esta função não retorna valores. Os registros
 * encontrados são apresentados diretamente no terminal.
 * @note A comparação é textual, inclusive para campos
 * declarados como numéricos.
 */
void table_select_where(DB* db, char* table_name,
                        char* field_name, char* value);

#endif