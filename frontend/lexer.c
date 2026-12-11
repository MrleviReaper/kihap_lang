#include "lexer.h"
#include <assert.h>
#include <stddef.h>
#include "log.h"
#include "files.h"

struct Token *get_tokens_from_file(const char *filename, struct SymbolTable *symbol_table, size_t *count, struct LexerError *error)
{
    assert(filename);
    assert(symbol_table);
    assert(count);
    assert(error);

    return NULL;
}

void dump_tokens(struct Token *tokens, size_t count, struct SymbolTable *symbol_table)
{
    assert(tokens);

    FLOG("<b><u>Tokens list:</u></b>");
    flog_non_formatted("[");

    for (size_t i = 0; i < count; i++)
    {
        dump_token(tokens + i, symbol_table);
        flog_non_formatted(", ");
    }

    flog_non_formatted("]\n\n");
}

void dump_token(struct Token *token, struct SymbolTable *symbol_table)
{
    assert(token);

    flog_non_formatted("%s(", get_str_token_type(token));

    switch (token->token_type)
    {
    case TT_NUM:
        flog_non_formatted("%d", token->data);
        break;
    case TT_ID:
        flog_non_formatted("'%s'{%d}", symbol_table->table[token->data], token->data);
        break;
    case TT_OP:
        flog_non_formatted("'%s'", get_str_operator((enum Operators)token->data));
        break;
    default:
        LOG("POLNAYA ZHOPAAAAA!!!!");
        assert(0 && "PIZDEC");
    }

    flog_non_formatted(")");
}

const char *get_str_operator(enum Operators op)
{
    return STR_OPERATORS[op];
}

const char *get_str_token_type(struct Token *token)
{
    assert(token);
    return STR_TOKEN_TYPES[token->token_type];
}

const char *get_str_lexer_error(struct LexerError *error)
{
    return STR_LEXER_ERRORS[error->error_type];
}
