#include "parser.h"

const char *get_str_statement_node(enum StatementNodes node)
{
    return STR_STATEMENT_NODES[node];
}

const char *get_str_operator_node(enum OperatorNodes node)
{
    return STR_OPERATOR_NODES[node];
}
