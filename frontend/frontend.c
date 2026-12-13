#include "frontend.h"
#include <assert.h>
#include "files.h"
#include "my_string.h"
#include "log.h"
#include "config.h"
#include "bin_tree.h"
#include "lexer.h"
#include "parser.h"
#include "scopes.h"

int run_compiler_frontend(const char *input_filename)
{
    assert(input_filename);

    struct String file_string = {};
    int res = read_file_to_string(input_filename, &file_string);
    if (res)
    {
        LOG("ERROR while reading file %s", input_filename);
        return res;
    }

    struct Name names_arr[MAX_NAMES_COUNT] = {};
    struct NamesTable names_table = {.table = names_arr};

    size_t tokens_count = 0;
    struct LexerError lexer_error = {};

    struct Token *tokens = get_tokens(&file_string,
                                      &names_table,
                                      &tokens_count,
                                      &lexer_error);

    free_ptr(file_string.p);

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
        return 1;
    }
    else
    {
        tree.root = res_node;
        tree.n_nodes = count_nodes(res_node);
        tree_dump(&tree, &names_table);
    }

    // AST освобождается в main с помощью free_all()
    free_symb_table(&names_table);
    free_ptr(tokens);

    return 0;
}
