#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "ast.h"
#include "symbol.h"

extern DataType check_type(AST *node, const char *scope);

typedef enum {
    IR_ASSIGN,
    IR_ADD,
    IR_SUB,
    IR_MUL,
    IR_DIV,
    IR_REM,
    IR_GT,
    IR_LT,
    IR_GE,
    IR_LE,
    IR_EQ,
    IR_NE,
    IR_PRINT,
    IR_SCAN,
    IR_LABEL,
    IR_GOTO,
    IR_IF_FALSE,
    IR_FUNC,
    IR_END_FUNC,
    IR_PARAM_DEF,
    IR_PARAM,
    IR_RETURN,
    IR_CALL,
    IR_AND,
    IR_OR,
    IR_NOT,
    IR_UNARY_MINUS
} IROp;

typedef struct IR {
    IROp op;
    char result[128];
    char arg1[128];
    char arg2[128];
    struct IR *next;
} IR;

//stores sequences of instructions in linked list
IR *ir_head = NULL;
IR *ir_tail = NULL;

void emit(IROp op, const char *result, const char *arg1, const char *arg2);
char *generate_expr(AST*);
void emit_args(AST*);
void emit_param_defs(AST*);
void generate_ir(AST*);
void generate_c();
void print_ir();
char *new_label();
int is_temp_var(const char *str);
int is_numeric_constant(const char *str);

int temp_count = 0;
int label_count = 0;
char active_function_name[128] = "";

char *new_temp_typed(DataType data_type)  //creates _t0,_t1,_t2,_t3 for intermediate calculations with specific type
{
    static char buffer[32];
    sprintf(buffer, "_t%d", temp_count++);
    char *name = strdup(buffer);
    add_symbol(name, SYM_VAR, active_function_name, data_type);
    return name;
}

char *new_temp()  //creates _t0,_t1,_t2,_t3 for intermediate calculations
{
    return new_temp_typed(TYPE_INT);
}

char *new_label()   
{
    static char buffer[32];
    sprintf(buffer,"L%d",label_count++);
    return strdup(buffer);
}

void emit_args(AST *node)  
{
    if(node == NULL) return;
    if(node->type == AST_SEQ)
    {
        emit_args(node->left);
        emit_args(node->right);
    }
    else
    {
        char *arg = generate_expr(node);
        emit(IR_PARAM, "", arg, "");
        free(arg);
    }
}

void emit_param_defs(AST *node)
{
    if(node == NULL) return;
    if(node->type == AST_SEQ)
    {
        emit_param_defs(node->left);
        emit_param_defs(node->right);
    }
    else
    {
        emit(IR_PARAM_DEF, "", node->name, "");
    }
}

//creates intermediate expressions
char *generate_expr(AST *node)
{
    if(node == NULL)
        return NULL;

    if(node->type == AST_NUM)
    {
        char *t = new_temp_typed(TYPE_INT);
        char value[32];
        sprintf(value,"%d",node->value);
        emit(IR_ASSIGN, t, value, "");
        return t;
    }

    if(node->type == AST_FLOAT_NUM)
    {
        char *t = new_temp_typed(TYPE_FLOAT);
        char value[64];
        sprintf(value,"%f",node->fvalue);
        emit(IR_ASSIGN, t, value, "");
        return t;
    }

    if(node->type == AST_VAR)
        return strdup(node->name);

    if(node->type == AST_ADD ||    //operator precedence is conserved here
       node->type == AST_SUB ||
       node->type == AST_MUL ||
       node->type == AST_DIV ||
       node->type == AST_REM)
    {
        char *left  = generate_expr(node->left);
        char *right = generate_expr(node->right);
        DataType dt = check_type(node, active_function_name);
        char *t = new_temp_typed(dt);
        IROp op;

        if(node->type == AST_ADD) op = IR_ADD;
        else if(node->type == AST_SUB) op = IR_SUB;
        else if(node->type == AST_MUL) op = IR_MUL;
        else if(node->type == AST_DIV) op = IR_DIV;
        else op = IR_REM;

        emit(op, t, left, right);  //expression created with required args
        free(left);
        free(right);
        return t;
    }

    if(node->type == AST_GT ||	//check if node has any conditional operator
       node->type == AST_LT ||
       node->type == AST_GE ||
       node->type == AST_LE ||
       node->type == AST_EQ ||
       node->type == AST_NE)
    {
        char *left  = generate_expr(node->left);
        char *right = generate_expr(node->right);
        char *t = new_temp_typed(TYPE_INT);
        IROp op;

        if(node->type == AST_GT) op = IR_GT;
        else if(node->type == AST_LT) op = IR_LT;
        else if(node->type == AST_GE) op = IR_GE;
        else if(node->type == AST_LE) op = IR_LE;
        else if(node->type == AST_EQ) op = IR_EQ;
        else op = IR_NE;

        emit(op, t, left, right);
        free(left);
        free(right);
        return t;
    }

    if(node->type == AST_AND || node->type == AST_OR)
    {
        char *left  = generate_expr(node->left);
        char *right = generate_expr(node->right);
        char *t = new_temp_typed(TYPE_INT);
        IROp op = (node->type == AST_AND) ? IR_AND : IR_OR;
        emit(op, t, left, right);
        free(left);
        free(right);
        return t;
    }

    if(node->type == AST_NOT)
    {
        char *sub = generate_expr(node->left);
        char *t = new_temp_typed(TYPE_INT);
        emit(IR_NOT, t, sub, "");
        free(sub);
        return t;
    }

    if(node->type == AST_UNARY_MINUS)
    {
        char *sub = generate_expr(node->left);
        DataType dt = check_type(node, active_function_name);
        char *t = new_temp_typed(dt);
        emit(IR_UNARY_MINUS, t, sub, "");
        free(sub);
        return t;
    }

    if(node->type == AST_CALL)  //for function call
    {
        emit_args(node->left);
        DataType dt = check_type(node, active_function_name);
        char *temp = new_temp_typed(dt);
        emit(IR_CALL, temp, node->name, "");
        return temp;
    }

    return NULL;
}

void generate_ir(AST *node)
{
    if(node == NULL)
        return;

    switch(node->type)
    {
        case AST_SEQ:
            generate_ir(node->left);
            generate_ir(node->right);
            break;

        case AST_ASSIGN:
        {
            char *rhs = generate_expr(node->right);
            emit(IR_ASSIGN, node->left->name, rhs, "");
            free(rhs);
            break;
        }

        case AST_PRINT:
        {
            if(node->left->type == AST_STRING)
            {
                emit(IR_PRINT, "", node->left->str, "");
            }
            else
            {
                char *v = generate_expr(node->left);
                if(v != NULL) {
                    emit(IR_PRINT, "", v, "");
                    free(v);
                }
            }
            break;
        }

        case AST_SCAN:
        {
            emit(IR_SCAN, "", node->left->name, "");
            break;
        }

        case AST_IF:
        {
            char *cond   = generate_expr(node->left);
            char *L_else = new_label();
            char *L_end  = new_label();

            emit(IR_IF_FALSE, "", cond, L_else);
            free(cond);
            generate_ir(node->right);          // then_branch is node->right directly
            emit(IR_GOTO, "", "", L_end);
            emit(IR_LABEL, "", L_else, "");

            if(node->third)                    // else_branch is node->third
                generate_ir(node->third);

            emit(IR_LABEL, "", L_end, "");
            free(L_else);
            free(L_end);
            break;
        }
        case AST_WHILE:
        {
            char *L0 = new_label();
            char *L1 = new_label();

            emit(IR_LABEL, "", L0, "");
            char *cond = generate_expr(node->left);
            emit(IR_IF_FALSE, "", cond, L1);
            free(cond);
            generate_ir(node->right);
            emit(IR_GOTO, "", "", L0);
            emit(IR_LABEL, "", L1, "");
            free(L0);
            free(L1);
            break;
        }

        case AST_FUNC:
        {
            strncpy(active_function_name, node->name, sizeof(active_function_name) - 1);
            active_function_name[sizeof(active_function_name) - 1] = '\0';

            emit(IR_FUNC, "", node->name, "");

            // emit PARAM_DEF for each parameter recursively
            emit_param_defs(node->left);

            generate_ir(node->right);
            emit(IR_END_FUNC, "", "", "");

            strcpy(active_function_name, "");
            break;
        }

        case AST_RETURN:
        {
            char *t = generate_expr(node->left);
            emit(IR_RETURN, "", t, "");
            free(t);
            break;
        }

        case AST_CALL:
        {
            emit_args(node->left);
            emit(IR_CALL, "", node->name, "");
            break;
        }

        case AST_DECL:
        {
            break;
        }

        default:
            break;
    }
}

void free_ir()
{
    IR *curr = ir_head;
    while(curr != NULL)
    {
        IR *next = curr->next;
        free(curr);
        curr = next;
    }
    ir_head = ir_tail = NULL;
}

int is_var_used_in_ir(const char *name)
{
    IR *t = ir_head;
    while(t)
    {
        if(strcmp(t->result, name) == 0 || strcmp(t->arg1, name) == 0 || strcmp(t->arg2, name) == 0)
            return 1;
        t = t->next;
    }
    return 0;
}

int get_function_param_count(const char *func_name)
{
    int count = 0;
    for (int i = 0; i < symcount; i++)
    {
        if (strcmp(symtab[i].scope_name, func_name) == 0 && symtab[i].type == SYM_PARAM)
        {
            count++;
        }
    }
    return count;
}

void reconstruct_call_args(IR *call_node, char *args_out, size_t max_len)
{
    args_out[0] = '\0';
    if (call_node == NULL || call_node->op != IR_CALL) return;

    int expected_params = get_function_param_count(call_node->arg1);
    if (expected_params == 0) return;

    char *collected_args[128];
    int collected_count = 0;

    int skip = 0;
    
    // Build path from ir_head to call_node to traverse backward
    int path_len = 0;
    IR *curr = ir_head;
    while (curr && curr != call_node) {
        path_len++;
        curr = curr->next;
    }
    
    if (path_len == 0) return;
    
    IR **path = malloc(path_len * sizeof(IR*));
    if (!path) {
        printf("Error: out of memory in reconstruct_call_args\n");
        clean_exit(1);
    }
    
    curr = ir_head;
    for (int i = 0; i < path_len; i++) {
        path[i] = curr;
        curr = curr->next;
    }
    
    for (int i = path_len - 1; i >= 0; i--) {
        IR *node = path[i];
        if (node->op == IR_CALL) {
            int sub_params = get_function_param_count(node->arg1);
            skip += sub_params;
        } else if (node->op == IR_PARAM) {
            if (skip > 0) {
                skip--;
            } else {
                if (collected_count < 128) {
                    collected_args[collected_count++] = node->arg1;
                }
                if (collected_count == expected_params) {
                    break;
                }
            }
        }
    }
    
    free(path);

    for (int i = collected_count - 1; i >= 0; i--) {
        if (i < collected_count - 1) {
            strncat(args_out, ",", max_len - strlen(args_out) - 1);
        }
        strncat(args_out, collected_args[i], max_len - strlen(args_out) - 1);
    }
}

void generate_c()
{
    FILE *f = fopen("output.c","w");

    if(!f){
        printf("Error creating output.c\n");
        return;
    }

    fprintf(f,"#include <stdio.h>\n\n");

    char current_scope[128] = "";

    // generate functions 
    IR *t = ir_head;

    while(t)
    {
        if(t->op == IR_FUNC)
        {
            strcpy(current_scope, t->arg1);
            // build signature from PARAM_DEF instructions 
            char sig[256] = "";
            IR *scan = t->next;

            // skip to first PARAM_DEF
            while(scan && scan->op != IR_PARAM_DEF && scan->op != IR_END_FUNC)
                scan = scan->next;

            // collect all PARAM_DEF 
            int first_param = 1;
            while(scan && scan->op == IR_PARAM_DEF)
            {
                if(!first_param) strcat(sig,",");
                strcat(sig,"int ");
                strcat(sig,scan->arg1);
                first_param = 0;
                scan = scan->next;
            }

            fprintf(f,"int %s(%s){\n", t->arg1, sig);

            /* Declare local variables directly from symbol table with their type */
            for(int i = 0; i < symcount; i++)
            {
                if(strcmp(symtab[i].scope_name, t->arg1) == 0 && symtab[i].type == SYM_VAR)
                {
                    if (!is_temp_var(symtab[i].name) || is_var_used_in_ir(symtab[i].name))
                    {
                        const char *type_name = "int";
                        if (symtab[i].data_type == TYPE_FLOAT) type_name = "float";
                        else if (symtab[i].data_type == TYPE_CHAR) type_name = "char";
                        fprintf(f,"    %s %s;\n", type_name, symtab[i].name);
                    }
                }
            }

            // advance t past PARAM_DEFs 
            t = t->next;
            while(t && t->op == IR_PARAM_DEF)
                t = t->next;

            // emit function body
            while(t && t->op != IR_END_FUNC)
            {
                if(t->op == IR_PRINT)
                {
                    if(t->arg1[0]=='"') {
                        fprintf(f,"    printf(\"%%s\\n\", %s);\n",t->arg1);
                    } else {
                        int idx = lookup_symbol(t->arg1, current_scope);
                        if (idx != -1 && symtab[idx].data_type == TYPE_FLOAT) {
                            fprintf(f,"    printf(\"%%f\\n\", %s);\n",t->arg1);
                        } else {
                            fprintf(f,"    printf(\"%%d\\n\", %s);\n",t->arg1);
                        }
                    }
                }
                else if(t->op == IR_RETURN)
                {
                    fprintf(f,"    return %s;\n",t->arg1);
                }
                else if(t->op == IR_PARAM)
                {
                    // skip 
                }
                else if(t->op == IR_CALL)
                {
                    char args[256];
                    reconstruct_call_args(t, args, sizeof(args));
                    if(strlen(t->result) > 0)
                        fprintf(f,"    %s = %s(%s);\n",t->result,t->arg1,args);
                    else
                        fprintf(f,"    %s(%s);\n",t->arg1,args);
                }
                else if(t->op == IR_LABEL)
                {
                    fprintf(f,"%s:\n",t->arg1);
                }
                else if(t->op == IR_GOTO)
                {
                    fprintf(f,"    goto %s;\n",t->arg2);
                }
                else if(t->op == IR_IF_FALSE)
                {
                    fprintf(f,"    if(!%s) goto %s;\n",t->arg1,t->arg2);
                }
                else if(t->op == IR_ASSIGN)
                {
                    if(strlen(t->result) > 0)
                        fprintf(f,"    %s = %s;\n",t->result,t->arg1);
                }
                else if(t->op == IR_NOT)
                {
                    fprintf(f,"    %s = !%s;\n",t->result,t->arg1);
                }
                else if(t->op == IR_UNARY_MINUS)
                {
                    fprintf(f,"    %s = -%s;\n",t->result,t->arg1);
                }
                else
                {
                    const char *op_str = "";
                    switch(t->op)
                    {
                        case IR_ADD: op_str = "+"; break;
                        case IR_SUB: op_str = "-"; break;
                        case IR_MUL: op_str = "*"; break;
                        case IR_DIV: op_str = "/"; break;
                        case IR_REM: op_str = "%"; break;
                        case IR_GT:  op_str = ">"; break;
                        case IR_LT:  op_str = "<"; break;
                        case IR_GE:  op_str = ">="; break;
                        case IR_LE:  op_str = "<="; break;
                        case IR_EQ:  op_str = "=="; break;
                        case IR_NE:  op_str = "!="; break;
                        case IR_AND: op_str = "&&"; break;
                        case IR_OR:  op_str = "||"; break;
                        default: break;
                    }
                    fprintf(f,"    %s = %s %s %s;\n",t->result,t->arg1,op_str,t->arg2);
                }

                t = t->next;
            }

            fprintf(f,"}\n\n");
            strcpy(current_scope, "");
        }

        if(t) t = t->next;
    }

    //generate main 
    t = ir_head;

    fprintf(f,"int main(){\n");

    /* Declare main-scope variables directly from symbol table with their type */
    for(int i = 0; i < symcount; i++)
    {
        if(strcmp(symtab[i].scope_name, "") == 0 && symtab[i].type == SYM_VAR)
        {
            if (!is_temp_var(symtab[i].name) || is_var_used_in_ir(symtab[i].name))
            {
                const char *type_name = "int";
                if (symtab[i].data_type == TYPE_FLOAT) type_name = "float";
                else if (symtab[i].data_type == TYPE_CHAR) type_name = "char";
                fprintf(f,"    %s %s;\n", type_name, symtab[i].name);
            }
        }
    }
    fprintf(f, "\n");

    while(t)
    {
        // skip function definitions 
        if(t->op == IR_FUNC)
        {
            while(t && t->op != IR_END_FUNC)
                t = t->next;
            if(t) t = t->next;
            continue;
        }

        else if(t->op == IR_CALL)
        {
            char args[256];
            reconstruct_call_args(t, args, sizeof(args));
            if(strlen(t->result) > 0)
                fprintf(f,"    %s = %s(%s);\n",t->result,t->arg1,args);
            else
                fprintf(f,"    %s(%s);\n",t->arg1,args);
        }

        else if(t->op == IR_PARAM)
        {
            t = t->next;
            continue;
        }

        else if(t->op == IR_PARAM_DEF)
        {
            t = t->next;
            continue;
        }

        else if(t->op == IR_PRINT)
        {
            if(t->arg1[0]=='"') {
                fprintf(f,"    printf(\"%%s\\n\", %s);\n",t->arg1);
            } else {
                int idx = lookup_symbol(t->arg1, "");
                if (idx != -1 && symtab[idx].data_type == TYPE_FLOAT) {
                    fprintf(f,"    printf(\"%%f\\n\", %s);\n",t->arg1);
                } else {
                    fprintf(f,"    printf(\"%%d\\n\", %s);\n",t->arg1);
                }
            }
        }

        else if(t->op == IR_SCAN)
        {
            int idx = lookup_symbol(t->arg1, "");
            if (idx != -1 && symtab[idx].data_type == TYPE_FLOAT) {
                fprintf(f,"    scanf(\"%%f\", &%s);\n",t->arg1);
            } else {
                fprintf(f,"    scanf(\"%%d\", &%s);\n",t->arg1);
            }
        }

        else if(t->op == IR_LABEL)
        {
            fprintf(f,"%s:\n",t->arg1);
        }

        else if(t->op == IR_GOTO)
        {
            fprintf(f,"    goto %s;\n",t->arg2);
        }

        else if(t->op == IR_IF_FALSE)
        {
            fprintf(f,"    if(!%s) goto %s;\n",t->arg1,t->arg2);
        }

        else if(t->op == IR_ASSIGN)
        {
            if(strlen(t->result) > 0)
                fprintf(f,"    %s = %s;\n",t->result,t->arg1);
        }

        else if(t->op == IR_NOT)
        {
            fprintf(f,"    %s = !%s;\n",t->result,t->arg1);
        }

        else if(t->op == IR_UNARY_MINUS)
        {
            fprintf(f,"    %s = -%s;\n",t->result,t->arg1);
        }

        else
        {
            const char *op_str = "";
            switch(t->op)
            {
                case IR_ADD: op_str = "+"; break;
                case IR_SUB: op_str = "-"; break;
                case IR_MUL: op_str = "*"; break;
                case IR_DIV: op_str = "/"; break;
                case IR_REM: op_str = "%"; break;
                case IR_GT:  op_str = ">"; break;
                case IR_LT:  op_str = "<"; break;
                case IR_GE:  op_str = ">="; break;
                case IR_LE:  op_str = "<="; break;
                case IR_EQ:  op_str = "=="; break;
                case IR_NE:  op_str = "!="; break;
                case IR_AND: op_str = "&&"; break;
                case IR_OR:  op_str = "||"; break;
                default: break;
            }
            fprintf(f,"    %s = %s %s %s;\n",t->result,t->arg1,op_str,t->arg2);
        }

        t = t->next;
    }

    fprintf(f,"\n    return 0;\n");
    fprintf(f,"}\n");

    fclose(f);
}

void print_ir()
{
    IR *t = ir_head;

    while(t)
    {
        switch(t->op)
        {
            case IR_PRINT:
                printf("PRINT %s\n",t->arg1);
                break;
            case IR_SCAN:
                printf("SCAN %s\n",t->arg1);
                break;
            case IR_LABEL:
                printf("%s:\n",t->arg1);
                break;
            case IR_IF_FALSE:
                printf("IF_FALSE %s GOTO %s\n",t->arg1,t->arg2);
                break;
            case IR_GOTO:
                printf("GOTO %s\n",t->arg2);
                break;
            case IR_CALL:
                printf("%s = CALL %s\n",t->result,t->arg1);
                break;
            case IR_PARAM:
                printf("PARAM %s\n",t->arg1);
                break;
            case IR_PARAM_DEF:
                printf("PARAM_DEF %s\n",t->arg1);
                break;
            case IR_FUNC:
                printf("FUNC %s\n",t->arg1);
                break;
            case IR_END_FUNC:
                printf("END_FUNC\n");
                break;
            case IR_RETURN:
                printf("RETURN %s\n",t->arg1);
                break;
            case IR_ASSIGN:
                printf("%s = %s\n",t->result,t->arg1);
                break;
            case IR_ADD:
                printf("%s = %s + %s\n",t->result,t->arg1,t->arg2);
                break;
            case IR_SUB:
                printf("%s = %s - %s\n",t->result,t->arg1,t->arg2);
                break;
            case IR_MUL:
                printf("%s = %s * %s\n",t->result,t->arg1,t->arg2);
                break;
            case IR_DIV:
                printf("%s = %s / %s\n",t->result,t->arg1,t->arg2);
                break;
            case IR_REM:
                printf("%s = %s %% %s\n",t->result,t->arg1,t->arg2);
                break;
            case IR_GT:
                printf("%s = %s > %s\n",t->result,t->arg1,t->arg2);
                break;
            case IR_LT:
                printf("%s = %s < %s\n",t->result,t->arg1,t->arg2);
                break;
            case IR_GE:
                printf("%s = %s >= %s\n",t->result,t->arg1,t->arg2);
                break;
            case IR_LE:
                printf("%s = %s <= %s\n",t->result,t->arg1,t->arg2);
                break;
            case IR_EQ:
                printf("%s = %s == %s\n",t->result,t->arg1,t->arg2);
                break;
            case IR_NE:
                printf("%s = %s != %s\n",t->result,t->arg1,t->arg2);
                break;
            case IR_AND:
                printf("%s = %s && %s\n",t->result,t->arg1,t->arg2);
                break;
            case IR_OR:
                printf("%s = %s || %s\n",t->result,t->arg1,t->arg2);
                break;
            case IR_NOT:
                printf("%s = !%s\n",t->result,t->arg1);
                break;
            case IR_UNARY_MINUS:
                printf("%s = -%s\n",t->result,t->arg1);
                break;
        }
        t=t->next;
    }
}

//adds instructions for ir list like emit("t1","a","+","b") 
void emit(IROp op, const char *result, const char *arg1, const char *arg2)
{
    IR *node = malloc(sizeof(IR));
    if (!node) {
        printf("Error: out of memory allocating IR node\n");
        clean_exit(1);
    }

    node->op = op;
    snprintf(node->result, sizeof(node->result), "%s", result ? result : "");
    snprintf(node->arg1,   sizeof(node->arg1),   "%s", arg1   ? arg1   : "");
    snprintf(node->arg2,   sizeof(node->arg2),   "%s", arg2   ? arg2   : "");

    node->next = NULL;

    if(ir_head == NULL)
        ir_head = ir_tail = node;
    else {
        ir_tail->next = node;
        ir_tail = node;
    }
}

int is_numeric_constant(const char *str)
{
    if (str == NULL || *str == '\0') return 0;
    int i = 0;
    if (str[0] == '-') {
        if (str[1] == '\0') return 0;
        i = 1;
    }
    for (; str[i] != '\0'; i++) {
        if (!isdigit((unsigned char)str[i])) return 0;
    }
    return 1;
}

int is_temp_var(const char *str)
{
    if (str == NULL || str[0] != '_' || str[1] != 't') return 0;
    if (str[2] == '\0') return 0;
    for (int i = 2; str[i] != '\0'; i++) {
        if (!isdigit((unsigned char)str[i])) return 0;
    }
    return 1;
}

typedef struct {
    char name[128];
    int value;
    int is_const;
} ConstVar;

static ConstVar consts[512];
static int const_count = 0;

static void set_const(const char *name, int value) {
    for (int i = 0; i < const_count; i++) {
        if (strcmp(consts[i].name, name) == 0) {
            consts[i].value = value;
            consts[i].is_const = 1;
            return;
        }
    }
    if (const_count < 512) {
        strncpy(consts[const_count].name, name, sizeof(consts[const_count].name) - 1);
        consts[const_count].name[sizeof(consts[const_count].name) - 1] = '\0';
        consts[const_count].value = value;
        consts[const_count].is_const = 1;
        const_count++;
    }
}

static int get_const(const char *name, int *val_out) {
    for (int i = 0; i < const_count; i++) {
        if (strcmp(consts[i].name, name) == 0) {
            if (consts[i].is_const) {
                *val_out = consts[i].value;
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

void optimize_ir(void)
{
    int changed = 1;
    while(changed)
    {
        changed = 0;
        const_count = 0; // reset constant map for this pass
        
        // Pass 1: Constant Propagation and Folding
        IR *t = ir_head;
        while(t)
        {
            int val1, val2;
            if(is_temp_var(t->arg1) && get_const(t->arg1, &val1))
            {
                sprintf(t->arg1, "%d", val1);
                changed = 1;
            }
            if(is_temp_var(t->arg2) && get_const(t->arg2, &val2))
            {
                sprintf(t->arg2, "%d", val2);
                changed = 1;
            }
            
            if(t->op == IR_ASSIGN)
            {
                if(is_temp_var(t->result) && is_numeric_constant(t->arg1))
                {
                    set_const(t->result, atoi(t->arg1));
                }
            }
            else if(t->op == IR_UNARY_MINUS)
            {
                if(is_temp_var(t->result) && is_numeric_constant(t->arg1))
                {
                    int val = -atoi(t->arg1);
                    t->op = IR_ASSIGN;
                    sprintf(t->arg1, "%d", val);
                    t->arg2[0] = '\0';
                    set_const(t->result, val);
                    changed = 1;
                }
            }
            else if(t->op == IR_NOT)
            {
                if(is_temp_var(t->result) && is_numeric_constant(t->arg1))
                {
                    int val = !atoi(t->arg1);
                    t->op = IR_ASSIGN;
                    sprintf(t->arg1, "%d", val);
                    t->arg2[0] = '\0';
                    set_const(t->result, val);
                    changed = 1;
                }
            }
            else if(t->op == IR_ADD || t->op == IR_SUB || t->op == IR_MUL || t->op == IR_DIV || t->op == IR_REM ||
                    t->op == IR_GT || t->op == IR_LT || t->op == IR_GE || t->op == IR_LE || t->op == IR_EQ || t->op == IR_NE ||
                    t->op == IR_AND || t->op == IR_OR)
            {
                if(is_temp_var(t->result) && is_numeric_constant(t->arg1) && is_numeric_constant(t->arg2))
                {
                    int v1 = atoi(t->arg1);
                    int v2 = atoi(t->arg2);
                    int res = 0;
                    int valid = 1;
                    switch(t->op)
                    {
                        case IR_ADD: res = v1 + v2; break;
                        case IR_SUB: res = v1 - v2; break;
                        case IR_MUL: res = v1 * v2; break;
                        case IR_DIV: 
                            if(v2 != 0) res = v1 / v2; 
                            else valid = 0; 
                            break;
                        case IR_REM: 
                            if(v2 != 0) res = v1 % v2; 
                            else valid = 0; 
                            break;
                        case IR_GT: res = v1 > v2; break;
                        case IR_LT: res = v1 < v2; break;
                        case IR_GE: res = v1 >= v2; break;
                        case IR_LE: res = v1 <= v2; break;
                        case IR_EQ: res = v1 == v2; break;
                        case IR_NE: res = v1 != v2; break;
                        case IR_AND: res = v1 && v2; break;
                        case IR_OR: res = v1 || v2; break;
                        default: valid = 0; break;
                    }
                    if(valid)
                    {
                        t->op = IR_ASSIGN;
                        sprintf(t->arg1, "%d", res);
                        t->arg2[0] = '\0';
                        set_const(t->result, res);
                        changed = 1;
                    }
                }
            }
            else if(t->op == IR_IF_FALSE)
            {
                if(is_numeric_constant(t->arg1))
                {
                    int val = atoi(t->arg1);
                    if(val == 0)
                    {
                        t->op = IR_GOTO;
                        t->arg1[0] = '\0';
                    }
                    else
                    {
                        t->op = IR_ASSIGN;
                        t->result[0] = '\0';
                        t->arg1[0] = '\0';
                        t->arg2[0] = '\0';
                    }
                    changed = 1;
                }
            }
            
            t = t->next;
        }
        
        // Pass 2: Dead Code Elimination (DCE)
        typedef struct {
            char name[128];
            int count;
        } TempUse;
        static TempUse uses[1024];
        int use_count = 0;
        
        IR *curr = ir_head;
        while(curr)
        {
            if(is_temp_var(curr->arg1))
            {
                int found = 0;
                for(int i=0; i<use_count; i++) {
                    if(strcmp(uses[i].name, curr->arg1) == 0) {
                        uses[i].count++;
                        found = 1;
                        break;
                    }
                }
                if(!found && use_count < 1024) {
                    strncpy(uses[use_count].name, curr->arg1, sizeof(uses[use_count].name) - 1);
                    uses[use_count].name[sizeof(uses[use_count].name) - 1] = '\0';
                    uses[use_count].count = 1;
                    use_count++;
                }
            }
            if(is_temp_var(curr->arg2))
            {
                int found = 0;
                for(int i=0; i<use_count; i++) {
                    if(strcmp(uses[i].name, curr->arg2) == 0) {
                        uses[i].count++;
                        found = 1;
                        break;
                    }
                }
                if(!found && use_count < 1024) {
                    strncpy(uses[use_count].name, curr->arg2, sizeof(uses[use_count].name) - 1);
                    uses[use_count].name[sizeof(uses[use_count].name) - 1] = '\0';
                    uses[use_count].count = 1;
                    use_count++;
                }
            }
            curr = curr->next;
        }
        
        IR *prev = NULL;
        curr = ir_head;
        while(curr)
        {
            int should_remove = 0;
            if(is_temp_var(curr->result))
            {
                int count = 0;
                for(int i=0; i<use_count; i++) {
                    if(strcmp(uses[i].name, curr->result) == 0) {
                        count = uses[i].count;
                        break;
                    }
                }
                if(count == 0) {
                    should_remove = 1;
                }
            }
            else if(curr->op == IR_ASSIGN && curr->result[0] == '\0' && curr->arg1[0] == '\0')
            {
                should_remove = 1;
            }
            
            if(should_remove)
            {
                IR *to_free = curr;
                if(prev == NULL)
                {
                    ir_head = curr->next;
                    curr = ir_head;
                }
                else
                {
                    prev->next = curr->next;
                    curr = curr->next;
                }
                if(to_free == ir_tail)
                {
                    ir_tail = prev;
                }
                free(to_free);
                changed = 1;
            }
            else
            {
                prev = curr;
                curr = curr->next;
            }
        }
    }
}
