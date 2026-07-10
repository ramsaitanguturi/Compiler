%{
#include <stdio.h>
#include <stdlib.h>
#include "symbol.h"
#include <string.h>
#include "ast.h"

AST *root;
char current_scope_name[128] = "";
extern int yylineno;
void yyerror(const char *s);
int yylex(void);
void free_ir(void);
%}

//variable types
%union {
    int num;
    double fnum;
    char* str;
    AST *node;
}

//tockens
%token <num> NUM
%token <fnum> FLOAT_NUM
%token <num> TYPE

%token <str> STRING
%token LT GT LE GE EQ NE
%token PRINT SCAN IF ELSE WHILE RETURN
%token PLUS MINUS MUL DIV REM ASSIGN
%token LPAREN RPAREN SEMICOLON
%token LBRACE RBRACE
%token FUNC COMMA
%token AND OR NOT UNARY_MINUS
%token <str> ID


//TYPES
%type <node> program stmt stmt_list expr add_expr term factor 
%type <node> param_list arg_list
%type <node> top_list function top
%type <node> matched_stmt unmatched_stmt

%destructor { if ($$ != root) free_ast($$); } <node>
%destructor { free($$); } <str>

//precedence
%left OR
%left AND
%left LT GT LE GE EQ NE
%left PLUS MINUS
%left MUL DIV REM



%%

//program order
program
    : top_list
        {
            root = $1;  /*final ast stored in root(redsult of $1)*/
        }
;
top_list:
      top_list top
        { $$ = new_node(AST_SEQ,$1,$2); }
    | top
        { $$ = $1; }
;
top:
      stmt
    | function
;
function:
    FUNC ID {
        if(lookup_symbol($2, "") == -1)
            add_symbol($2, SYM_FUNC, "", TYPE_INT);
        strncpy(current_scope_name, $2, sizeof(current_scope_name) - 1);
        current_scope_name[sizeof(current_scope_name) - 1] = '\0';
    } LPAREN param_list RPAREN LBRACE stmt_list RBRACE
{
    strcpy(current_scope_name, "");
    $$ = new_func($2, $5, $8);  /*$2 is name, $5 is param_list, $8 is stmt_list*/
    free($2);
}
;
//statements (production rules)
stmt_list
    : stmt
        { $$ = $1; }
    | stmt_list stmt
        { $$ = new_node(AST_SEQ,$1,$2); }
    ;

stmt
    : matched_stmt     /*solves dangling else problem*/
    | unmatched_stmt	/*matched for if else and unmatched for if only*/
    ;
    
matched_stmt
    : IF LPAREN expr RPAREN matched_stmt ELSE matched_stmt
        { $$ = new_if($3,$5,$7); }
    | ID ASSIGN expr SEMICOLON
        { 
        if(lookup_symbol($1, current_scope_name) == -1)              // for semantic analysis we use lookup
            add_symbol($1, SYM_VAR, current_scope_name, TYPE_INT);
        $$ = new_assign(new_var($1),$3); 
        free($1);
        }
    | TYPE ID SEMICOLON
        {
            int idx = lookup_symbol($2, current_scope_name);
            if (idx != -1 && strcmp(symtab[idx].scope_name, current_scope_name) == 0) {
                printf("Semantic Error: Line %d: variable %s already declared in this scope\n", yylineno, $2);
                clean_exit(1);
            }
            add_symbol($2, SYM_VAR, current_scope_name, $1);
            $$ = new_decl($1, $2);
            free($2);
        }
    | TYPE ID ASSIGN expr SEMICOLON
        {
            int idx = lookup_symbol($2, current_scope_name);
            if (idx != -1 && strcmp(symtab[idx].scope_name, current_scope_name) == 0) {
                printf("Semantic Error: Line %d: variable %s already declared in this scope\n", yylineno, $2);
                clean_exit(1);
            }
            add_symbol($2, SYM_VAR, current_scope_name, $1);
            $$ = new_node(AST_SEQ, new_decl($1, $2), new_assign(new_var($2), $4));
            free($2);
        }
    | ID LPAREN arg_list RPAREN SEMICOLON
        {
            if(lookup_symbol($1, "") == -1) {
                printf("Semantic Error: Line %d: function %s not declared\n", yylineno, $1);
                clean_exit(1);
            }
            $$ = new_call($1, $3);
            free($1);
        }
    | PRINT expr SEMICOLON
        { $$ = new_print($2); }
    | PRINT STRING SEMICOLON
        { 
            $$ = new_print(new_string($2)); 
            free($2);
        }
   | SCAN ID SEMICOLON
    {
        if(lookup_symbol($2, current_scope_name) == -1)
            add_symbol($2, SYM_VAR, current_scope_name, TYPE_INT);
        $$ = new_scan(new_var($2));
        free($2);
    }
    | WHILE LPAREN expr RPAREN matched_stmt
        { $$ = new_while($3,$5); }
    | LBRACE stmt_list RBRACE
        { $$ = $2; }
    | RETURN expr SEMICOLON
        { $$ = new_return($2); }
    ;

unmatched_stmt
    : IF LPAREN expr RPAREN stmt
        { $$ = new_if($3,$5,NULL); }

    | IF LPAREN expr RPAREN matched_stmt ELSE unmatched_stmt
        { $$ = new_if($3,$5,$7); }
    ;
    
//expressions
expr:
      expr GT add_expr   { $$ = new_node(AST_GT, $1, $3); }
    | expr LT add_expr   { $$ = new_node(AST_LT, $1, $3); }
    | expr GE add_expr   { $$ = new_node(AST_GE, $1, $3); }
    | expr LE add_expr   { $$ = new_node(AST_LE, $1, $3); }
    | expr EQ add_expr   { $$ = new_node(AST_EQ, $1, $3); }
    | expr NE add_expr   { $$ = new_node(AST_NE, $1, $3); }
    | expr AND expr      { $$ = new_node(AST_AND, $1, $3); }
    | expr OR expr       { $$ = new_node(AST_OR, $1, $3); }
    | add_expr           { $$ = $1; }
;

add_expr:
      add_expr PLUS term   { $$ = new_node(AST_ADD, $1, $3); }
    | add_expr MINUS term  { $$ = new_node(AST_SUB, $1, $3); }
    | term                 { $$ = $1; }
;

//arithmatic terms
term:
      term MUL factor
        {
             $$ = new_node(AST_MUL, $1, $3);
        }

    | term DIV factor
        {
            $$ = new_node(AST_DIV, $1, $3);
        }
       
  | term REM factor
	{
	    $$ = new_node(AST_REM, $1, $3);
	}  

    | factor
        {
            $$ = $1;
        }
;

//factors
factor:
      NUM
        {
            $$ = new_num($1);
        }

    | FLOAT_NUM
        {
            $$ = new_float_num($1);
        }

    | ID
        {
             if(lookup_symbol($1, current_scope_name) == -1)   /*if non declared variables get accessed then error*/
	    {
		printf("Semantic Error: Line %d: variable %s not declared\n", yylineno, $1);
		clean_exit(1);
	    }
            $$ = new_var($1);
            free($1);
	}
 
    | LPAREN expr RPAREN
        {
            $$ = $2;
        }
     | ID LPAREN arg_list RPAREN
        {
    if(lookup_symbol($1, "") == -1) // functions are global scope ""
    {
        printf("Semantic Error: Line %d: function %s not declared\n", yylineno, $1);
        clean_exit(1);
    }

    $$ = new_call($1,$3);
    free($1);
}
    | MINUS factor %prec UNARY_MINUS
        {
            $$ = new_node(AST_UNARY_MINUS, $2, NULL);
        }
    | NOT factor
        {
            $$ = new_node(AST_NOT, $2, NULL);
        }
;
param_list:
    ID   						/*for only one param*/
        { 
            int idx = lookup_symbol($1, current_scope_name);
            if (idx != -1 && strcmp(symtab[idx].scope_name, current_scope_name) == 0) {
                printf("Semantic Error: Line %d: duplicate parameter name '%s'\n", yylineno, $1);
                clean_exit(1);
            }
	    add_symbol($1, SYM_PARAM, current_scope_name, TYPE_INT);
	    $$ = new_var($1);
            free($1);
        } 
        
    | param_list COMMA ID				/*for only multiple param*/ 
    
    {
        int idx = lookup_symbol($3, current_scope_name);
        if (idx != -1 && strcmp(symtab[idx].scope_name, current_scope_name) == 0) {
            printf("Semantic Error: Line %d: duplicate parameter name '%s'\n", yylineno, $3);
            clean_exit(1);
        }
        add_symbol($3, SYM_PARAM, current_scope_name, TYPE_INT);
        $$ = new_node(AST_SEQ,$1,new_var($3));
        free($3);
    }
    |      { $$ = NULL; }
;

arg_list:
      expr               { $$ = $1; }
    | arg_list COMMA expr { $$ = new_node(AST_SEQ,$1,$3); }
    |     { $$ = NULL; }
;
%%

void yyerror(const char *s) {       /*error handeling*/
    printf("Syntax error: Line %d: %s\n", yylineno, s);
}

void generate_ir(AST *node);       /*genereates intermedite representation*/
void print_ir();
void generate_c();			/*generates output.c*/
void optimize_ir(void);

DataType check_type(AST *node, const char *scope)
{
    if (node == NULL) return TYPE_INT; // default
    if (node->type == AST_NUM) return TYPE_INT;
    if (node->type == AST_FLOAT_NUM) return TYPE_FLOAT;
    if (node->type == AST_STRING) return TYPE_CHAR;
    if (node->type == AST_VAR)
    {
        int idx = lookup_symbol(node->name, scope);
        if (idx != -1) return symtab[idx].data_type;
        return TYPE_INT; // default
    }
    if (node->type == AST_CALL)
    {
        int idx = lookup_symbol(node->name, "");
        if (idx != -1) return symtab[idx].data_type;
        return TYPE_INT;
    }
    if (node->type == AST_UNARY_MINUS || node->type == AST_NOT)
    {
        return check_type(node->left, scope);
    }
    if (node->type == AST_ADD || node->type == AST_SUB || node->type == AST_MUL || node->type == AST_DIV || node->type == AST_REM)
    {
        DataType t1 = check_type(node->left, scope);
        DataType t2 = check_type(node->right, scope);
        if (t1 != t2) {
            if (t1 == TYPE_FLOAT || t2 == TYPE_FLOAT) return TYPE_FLOAT;
            if (t1 == TYPE_CHAR || t2 == TYPE_CHAR) return TYPE_INT;
        }
        return t1;
    }
    if (node->type == AST_GT || node->type == AST_LT || node->type == AST_GE || node->type == AST_LE || node->type == AST_EQ || node->type == AST_NE || node->type == AST_AND || node->type == AST_OR)
    {
        return TYPE_INT;
    }
    return TYPE_INT;
}

void check_function_call(AST *node, const char *scope)
{
    if (node->type != AST_CALL) return;
    
    int param_indices[128];
    int param_count = 0;
    for(int i = 0; i < symcount; i++)
    {
        if(strcmp(symtab[i].scope_name, node->name) == 0 && symtab[i].type == SYM_PARAM)
        {
            if (param_count < 128) {
                param_indices[param_count++] = i;
            }
        }
    }
    
    AST *arg = node->left;
    int arg_index = 0;
    while(arg)
    {
        AST *current_arg = arg;
        if(arg->type == AST_SEQ)
        {
            current_arg = arg->left;
            arg = arg->right;
        }
        else
        {
            arg = NULL;
        }
        
        if (current_arg)
        {
            DataType t_arg = check_type(current_arg, scope);
            if(arg_index < param_count)
            {
                DataType t_param = symtab[param_indices[arg_index]].data_type;
                if(t_arg != t_param)
                {
                    printf("Semantic Warning: Line %d: Type mismatch in call to function '%s' at argument %d. Expected %s, got %s\n",
                           node->lineno,
                           node->name,
                           arg_index + 1,
                           (t_param == TYPE_INT) ? "int" : (t_param == TYPE_FLOAT) ? "float" : "char",
                           (t_arg == TYPE_INT) ? "int" : (t_arg == TYPE_FLOAT) ? "float" : "char");
                }
            }
            arg_index++;
        }
    }
    
    if(arg_index != param_count)
    {
        printf("Semantic Warning: Line %d: Argument count mismatch in call to function '%s'. Expected %d, got %d\n",
               node->lineno, node->name, param_count, arg_index);
    }
}

void semantic_type_check(AST *node, const char *scope)
{
    if (node == NULL) return;

    if (node->type == AST_ASSIGN)
    {
        DataType t_lhs = check_type(node->left, scope);
        DataType t_rhs = check_type(node->right, scope);
        if (t_lhs != t_rhs)
        {
            printf("Semantic Warning: Line %d: Type mismatch in assignment to '%s'. LHS is %s, RHS is %s\n",
                   node->lineno,
                   node->left->name,
                   (t_lhs == TYPE_INT) ? "int" : (t_lhs == TYPE_FLOAT) ? "float" : "char",
                   (t_rhs == TYPE_INT) ? "int" : (t_rhs == TYPE_FLOAT) ? "float" : "char");
        }
    }
    else if (node->type == AST_FUNC)
    {
        semantic_type_check(node->right, node->name);
        return;
    }
    else if (node->type == AST_CALL)
    {
        check_function_call(node, scope);
    }
    
    semantic_type_check(node->left, scope);
    semantic_type_check(node->right, scope);
    semantic_type_check(node->third, scope);
}

void clean_exit(int code)
{
    if (root) {
        free_ast(root);
        root = NULL;
    }
    free_ir();
    free_symbols();
    exit(code);
}

int main()
{
    printf("Enter program:\n");

    if(yyparse() != 0 || root == NULL){
        printf("Parsing failed\n");
        clean_exit(1);
    }

    semantic_type_check(root, "");
    generate_ir(root);
    optimize_ir();
    print_ir();
    generate_c();

    printf("\nC code generated in output.c\n");

    free_ast(root);
    free_ir();
    free_symbols();

    return 0;
}
