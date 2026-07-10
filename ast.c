#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

extern int yylineno;

// Helper to allocate a zero-initialized AST node
static AST* alloc_ast()
{
    AST* node = malloc(sizeof(AST));
    if (node) {
        node->type = 0;
        node->left = NULL;
        node->right = NULL;
        node->third = NULL;
        node->value = 0;
        node->fvalue = 0.0;
        node->name = NULL;
        node->str = NULL;
        node->lineno = yylineno;
    }
    return node;
}

//number
AST* new_num(int value)
{
    AST* node = alloc_ast();
    node->type = AST_NUM;
    node->value = value;
    return node;
}

//float number
AST* new_float_num(double value)
{
    AST* node = alloc_ast();
    if (node) {
        node->type = AST_FLOAT_NUM;
        node->fvalue = value;
    }
    return node;
}

//variable
AST* new_var(char *name)
{
    AST* node = alloc_ast();
    node->type = AST_VAR;
    node->name = strdup(name);
    return node;
}

//string
AST* new_string(char *str)
{
    AST* node = alloc_ast();
    node->type = AST_STRING;
    node->str = strdup(str);
    return node;
}

//new node for sequences
AST* new_node(NodeType type, AST *left, AST *right)
{
    AST* node = alloc_ast();
    node->type = type;
    node->left = left;
    node->right = right;
    return node;
}

//for assignment
AST* new_assign(AST *var, AST *expr)
{
    AST* node = alloc_ast();
    node->type = AST_ASSIGN;
    node->left = var;
    node->right = expr;
    return node;
}

//for printing
AST* new_print(AST *expr)
{
    AST* node = alloc_ast();
    node->type = AST_PRINT;
    node->left = expr;
    return node;
}

//for input
AST* new_scan(AST *var)
{
    AST* node = alloc_ast();
    node->type = AST_SCAN;
    node->left = var;
    return node;
}

//if has condition , then , else as its branch here
AST* new_if(AST *cond, AST *then_branch, AST *else_branch)
{
    AST* node = alloc_ast();
    node->type = AST_IF;
    node->left = cond;
    node->right = then_branch;
    node->third = else_branch;
    return node;
}

//for while it is condition and body as branches
AST* new_while(AST *cond, AST *body)
{
    AST *node = alloc_ast();
    node->type = AST_WHILE;
    node->left = cond;
    node->right = body;
    return node;
}

//for function it has parameters and body as branches
AST* new_func(char *name, AST *params, AST *body)
{
    AST *node = alloc_ast();
    node->type = AST_FUNC;
    node->name = strdup(name);
    node->left = params;
    node->right = body;
    return node;
}

//function call
AST* new_call(char *name, AST *args)
{
    AST *node = alloc_ast();
    node->type = AST_CALL;
    node->name = strdup(name);
    node->left = args;
    return node;
}

//return
AST* new_return(AST *expr)
{
    AST *node = alloc_ast();
    node->type = AST_RETURN;
    node->left = expr;
    return node;
}

AST* new_decl(int dtype, char *name)
{
    AST* node = alloc_ast();
    if (node) {
        node->type = AST_DECL;
        node->value = dtype;
        node->name = strdup(name);
    }
    return node;
}

//recursive AST deallocation
void free_ast(AST *node)
{
    if (node == NULL) return;
    free_ast(node->left);
    free_ast(node->right);
    free_ast(node->third);

    if (node->name) free(node->name);
    if (node->str) free(node->str);
    free(node);
}
