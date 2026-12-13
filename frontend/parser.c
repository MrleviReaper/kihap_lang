#include "parser.h"
#include <assert.h>
#include "log.h"
#include "lexer.h"
#include "bin_tree.h"

Node *grammar(struct Token *tokens, size_t count, struct SymbolTable *symbol_table)
{
    assert(tokens);
    assert(symbol_table);

    struct ParserData data = {.tokens = tokens,
                              .count = count,
                              .symbol_table = symbol_table,
                              .index = 0};

    Node *result = assignation(&data);
    if (!is_end || result->type == DT_ERROR)
    {
        result->type = DT_ERROR;
        result->data = (int)data.index;
    }

    return result;
}

Node *assignation(struct ParserData *data)
{
    assert(data);

    Node *res1 = id(data);
    check_error(res1);

    if (!is_assignation)
        return error_node;

    Node *op = make_node_by_token(&curr_token);
    data->index++;

    Node *res2 = expression(data);
    check_error(res2);

    op->left = res1;
    op->right = res2;
    return op;
}

Node *expression(struct ParserData *data)
{
    assert(data);

    Node *res1 = term(data); // в случае ошибки все равно не зайдет в цикл так что можно не проверять
    while (is_add_sub)
    {
        Node *op = make_node_by_token(&curr_token);
        data->index++;
        Node *res2 = term(data);
        op->left = res1;
        op->right = res2;
        res1 = op;
    }
    return res1;
}

Node *term(struct ParserData *data)
{
    assert(data);

    Node *res1 = factor(data); // в случае ошибки все равно не зайдет в цикл так что можно не проверять
    while (is_mul_div)
    {
        Node *op = make_node_by_token(&curr_token);
        data->index++;
        Node *res2 = factor(data);
        op->left = res1;
        op->right = res2;
        res1 = op;
    }
    return res1;
}

Node *factor(struct ParserData *data)
{
    assert(data);

    Node *res = NULL;

    if (is_left_bracket)
    {
        data->index++;

        res = expression(data);
        check_error(res);

        if (!is_right_bracket)
            return error_node;

        data->index++;
    }
    else if (is_id)
    {
        res = id(data);
    }
    else if (is_unary)
    {
        res = unary_op(data);
    }
    else
    {
        res = num(data);
    }

    return res;
}

Node *unary_op(struct ParserData *data)
{
    assert(data);

    if (!is_unary)
        return error_node;

    Node *res = make_node_by_token(&curr_token);

    data->index++;
    if (!is_left_bracket)
        return error_node;
    data->index++;

    Node *arg = expression(data);
    check_error(arg);

    if (!is_right_bracket)
        return error_node;
    data->index++;

    res->left = arg;
    return res;
}

Node *num(struct ParserData *data)
{
    assert(data);

    if (is_num)
    {
        Node *res = make_node_by_token(&curr_token);
        data->index++;
        return res;
    }
    else
        return error_node;
}

Node *id(struct ParserData *data)
{
    assert(data);

    if (is_id)
    {
        Node *res = make_node_by_token(&curr_token);
        data->index++;
        return res;
    }
    else
        return error_node;
}

Node *make_node_by_token(struct Token *token)
{
    assert(token);

    switch (token->token_type)
    {
    case TT_NUM:
        return make_new_node(DT_NUM, token->data, NULL, NULL);
    case TT_ID:
        return make_new_node(DT_ID, token->data, NULL, NULL);
    case TT_OP:
        switch ((enum LexerOperators)token->data)
        {
        case OP_VAR:
            return make_new_node(DT_OP, (int)NODE_VAR, NULL, NULL);
        case OP_ASSIGN:
            return make_new_node(DT_OP, (int)NODE_ASSIGNATION, NULL, NULL);
        case OP_ADD:
            return make_new_node(DT_OP, (int)NODE_ADD, NULL, NULL);
        case OP_SUB:
            return make_new_node(DT_OP, (int)NODE_SUB, NULL, NULL);
        case OP_MUL:
            return make_new_node(DT_OP, (int)NODE_MUL, NULL, NULL);
        case OP_DIV:
            return make_new_node(DT_OP, (int)NODE_DIV, NULL, NULL);
        case OP_SQRT:
            return make_new_node(DT_OP, (int)NODE_SQRT, NULL, NULL);
        case OP_GT:
            return make_new_node(DT_OP, (int)NODE_GT, NULL, NULL);
        case OP_LT:
            return make_new_node(DT_OP, (int)NODE_LT, NULL, NULL);
        case OP_EQ:
            return make_new_node(DT_OP, (int)NODE_EQ, NULL, NULL);
        case OP_NEQ:
            return make_new_node(DT_OP, (int)NODE_NEQ, NULL, NULL);
        case OP_IF:
            return make_new_node(DT_OP, (int)NODE_IF, NULL, NULL);
        case OP_WHILE:
            return make_new_node(DT_OP, (int)NODE_WHILE, NULL, NULL);
        case OP_BREAK:
            return make_new_node(DT_OP, (int)NODE_BREAK, NULL, NULL);
        case OP_FUNC:
            return make_new_node(DT_OP, (int)NODE_FUNC, NULL, NULL);
        case OP_RET:
            return make_new_node(DT_OP, (int)NODE_RET, NULL, NULL);
        case OP_INPUT:
            return make_new_node(DT_OP, (int)NODE_INPUT, NULL, NULL);
        case OP_OUTPUT:
            return make_new_node(DT_OP, (int)NODE_OUTPUT, NULL, NULL);
        default:
            LOG("WARNING: incorrect token op type to make node, return error!");
            return error_node;
        }
    default:
        LOG("БЛЯЯЯЯЯ ЧЕ ЗА ХУЙНЯ Я ЕЕ МАМУ ЕБАЛ");
        return error_node;
    }
}

const char *get_str_statement_node(enum StatementNodes node)
{
    return STR_STATEMENT_NODES[node];
}

const char *get_str_operator_node(enum OperatorNodes node)
{
    return STR_OPERATOR_NODES[node];
}
