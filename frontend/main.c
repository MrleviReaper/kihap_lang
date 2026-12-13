#include "log.h"
#include "config.h"
#include "mem_allocator.h"
#include "bin_tree.h"
#include "lexer.h"
#include "parser.h"
#include "scopes.h"

int main(void)
{
    restart_log();

    if (init_allocator())
    {
        LOG("ERROR: can not init memory allocator: there are few memory!");
        return 1;
    }

    const char *input_filename = DEFAULT_INPUT_FILE_NAME;

    struct Name names_arr[MAX_NAMES_COUNT] = {};
    struct NamesTable names_table = {.table = names_arr};

    size_t tokens_count = 0;
    struct LexerError lexer_error = {};

    struct Token *tokens = get_tokens_from_file(input_filename,
                                                &names_table,
                                                &tokens_count,
                                                &lexer_error);

    if (lexer_error.error_type != LE_OK || !tokens)
    {
        LOG("Error while parsing file %s: %s (line %u, pos %u)",
            input_filename, get_str_lexer_error(&lexer_error),
            lexer_error.line, lexer_error.pos);
        return lexer_error.error_type;
    }

    struct BinTree tree = {};
    struct SymbolTable symbol_table = {};
    Node *res_node = grammar(tokens, tokens_count, &names_table, &symbol_table);

    if (res_node->type == DT_ERROR)
    {
        struct Token error_token = tokens[res_node->data];
        LOG("Syntax error at line %u, pos %u", error_token.line, error_token.pos);
    }
    else
    {
        tree.root = res_node;
        tree.n_nodes = count_nodes(res_node);
        tree_dump(&tree, &names_table);
    }

    free_all();
    free_symb_table(&names_table);
    free_ptr(tokens);

    close_log();

    return 0;
}
