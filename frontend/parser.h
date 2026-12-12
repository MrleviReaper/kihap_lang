#ifndef PARSER_H
#define PARSER_H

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
    "NODE_VAR",
    "NODE_ASSIGNATION",
    "NODE_ADD",
    "NODE_SUB",
    "NODE_MUL",
    "NODE_DIV",
    "NODE_SQRT",
    "NODE_GT",
    "NODE_LT",
    "NODE_EQ",
    "NODE_NEQ",
    "NODE_IF",
    "NODE_IF_ELSE",
    "NODE_WHILE",
    "NODE_BREAK",
    "NODE_FUNC",
    "NODE_RET",
    "NODE_CALL",
    "NODE_INPUT",
    "NODE_OUTPUT",
};

const char *get_str_statement_node(enum StatementNodes node);
const char *get_str_operator_node(enum OperatorNodes node);

#endif
