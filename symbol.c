#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol.h"
#include "ast.h"

Symbol *symtab = NULL;  /*stores all variables,functions,parameters*/
int symcount = 0;
int symcap = 0;

void add_symbol(char *name, SymbolType type, const char *scope_name, DataType data_type) /*adds every symbol to table*/
{
    if (symcount >= symcap)
    {
        symcap = (symcap == 0) ? 16 : symcap * 2;
        Symbol *new_symtab = realloc(symtab, symcap * sizeof(Symbol));
        if (!new_symtab)
        {
            printf("Error: symbol table out of memory\n");
            clean_exit(1);
        }
        symtab = new_symtab;
    }

    strncpy(symtab[symcount].name, name, sizeof(symtab[symcount].name) - 1);
    symtab[symcount].name[sizeof(symtab[symcount].name) - 1] = '\0'; /* ensure null-termination */
    symtab[symcount].type = type;	     /*stores type like var,function,parameter*/
    
    strncpy(symtab[symcount].scope_name, scope_name, sizeof(symtab[symcount].scope_name) - 1);
    symtab[symcount].scope_name[sizeof(symtab[symcount].scope_name) - 1] = '\0'; /* ensure null-termination */
    
    symtab[symcount].data_type = data_type;
    
    symcount++;
}

int lookup_symbol(char *name, const char *scope_name)
{
    /* First pass: search in the specified scope (usually local) */
    for(int i = symcount - 1; i >= 0; i--)
    {
        if(strcmp(symtab[i].name, name) == 0 && strcmp(symtab[i].scope_name, scope_name) == 0)
            return i;
    }
    
    /* Second pass fallback: search in global scope "" (if we are inside a function scope) */
    if(strcmp(scope_name, "") != 0)
    {
        for(int i = symcount - 1; i >= 0; i--)
        {
            if(strcmp(symtab[i].name, name) == 0 && strcmp(symtab[i].scope_name, "") == 0)
                return i;
        }
    }
    
    return -1;
}

void free_symbols(void)
{
    if (symtab)
    {
        free(symtab);
        symtab = NULL;
    }
    symcount = 0;
    symcap = 0;
}

