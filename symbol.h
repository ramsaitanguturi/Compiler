#ifndef SYMBOL_H    /*helps so that declarations are not duplicated*/
#define SYMBOL_H

typedef enum {
    SYM_VAR,
    SYM_FUNC,
    SYM_PARAM
} SymbolType;

typedef enum {
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_CHAR
} DataType;

typedef struct {
    char name[128];
    SymbolType type;
    char scope_name[128];
    DataType data_type;
} Symbol;

extern Symbol *symtab;  /*here extern makes sure that double declaration doesnt happen*/
extern int symcount;

void add_symbol(char *name, SymbolType type, const char *scope_name, DataType data_type);
int lookup_symbol(char *name, const char *scope_name);
void free_symbols(void);

#endif

