#ifndef PARSER_H
#define PARSER_H

#include <stddef.h>
#include "bin_tree.h"

enum StatementNodes
{
    NODE_STATEMENT,
    NODE_FUNC_STATEMENT,
    NODE_FUNC_HEADER,
    // NODE_ARGS,
};

static const char *STR_STATEMENT_NODES[] = {
    "NODE_STATEMENT",
    "NODE_FUNC_STATEMENT",
    "NODE_FUNC_HEADER",
    // "NODE_ARGS",
};

enum OperatorNodes
{
    NODE_VAR,
    NODE_ASSIGNATION,
    NODE_ADD,
    NODE_SUB,
    NODE_MUL,
    NODE_DIV,
    NODE_SQRT,
    NODE_GT,
    NODE_LT,
    NODE_EQ,
    NODE_NEQ,
    NODE_IF,
    NODE_IF_ELSE,
    NODE_WHILE,
    NODE_BREAK,
    NODE_FUNC,
    NODE_RET,
    NODE_CALL,
    NODE_INPUT,
    NODE_OUTPUT,
};

static const char *STR_OPERATOR_NODES[] = {
    "VAR",
    "=",
    "+",
    "-",
    "*",
    "/",
    "SQRT",
    ">",
    "<",
    "==",
    "!=",
    "IF",
    "IF-ELSE",
    "WHILE",
    "BREAK",
    "FUNC",
    "RET",
    "CALL",
    "INPUT",
    "OUTPUT",
};

struct ParserData
{
    struct Token *tokens;
    size_t count;
    struct SymbolTable *symbol_table;
    size_t index;
};

#define check_error(node)           \
    {                               \
        if (node->type == DT_ERROR) \
            return node;            \
    }

#define error_node make_new_node(DT_ERROR, 0, NULL, NULL)
#define is_end (tokens[data.index].token_type == TT_OP && tokens[data.index].data == (int)OP_END)
#define curr_token (data->tokens[data->index])
#define is_id (curr_token.token_type == TT_ID)
#define is_num (curr_token.token_type == TT_NUM)
#define is_add_sub (curr_token.token_type == TT_OP && (curr_token.data == (int)OP_ADD || curr_token.data == (int)OP_SUB))
#define is_mul_div (curr_token.token_type == TT_OP && (curr_token.data == (int)OP_MUL || curr_token.data == (int)OP_DIV))
#define is_unary (curr_token.token_type == TT_OP && curr_token.data == (int)OP_SQRT)
#define is_left_bracket (curr_token.token_type == TT_OP && curr_token.data == (int)OP_LEFT_BRACKET)
#define is_right_bracket (curr_token.token_type == TT_OP && curr_token.data == (int)OP_RIGHT_BRACKET)
#define is_assignation (curr_token.token_type == TT_OP && curr_token.data == (int)OP_ASSIGN)

Node *grammar(struct Token *tokens, size_t count, struct SymbolTable *symbol_table);
Node *assignation(struct ParserData *data);
Node *expression(struct ParserData *data);
Node *term(struct ParserData *data);
Node *factor(struct ParserData *data);
Node *unary_op(struct ParserData *data);
Node *num(struct ParserData *data);
Node *id(struct ParserData *data);

Node *make_node_by_token(struct Token *token);

const char *get_str_statement_node(enum StatementNodes node);
const char *get_str_operator_node(enum OperatorNodes node);

#endif
