#include "log.h"
#include "lexer.h"
#include "config.h"

int main(void)
{
    restart_log();

    const char *input_filename = DEFAULT_INPUT_FILE_NAME;

    struct Symbol symbol_arr[MAX_SYMBOLS_COUNT] = {};
    struct SymbolTable symbol_table = {.table = symbol_arr};

    size_t tokens_count = 0;
    struct LexerError lexer_error = {};

    struct Token *tokens = get_tokens_from_file(input_filename,
                                                &symbol_table,
                                                &tokens_count,
                                                &lexer_error);

    if (lexer_error.error_type != LE_OK)
    {
        LOG("Error while parsing file %s: %s (line %u, pos %u)",
            input_filename, get_str_lexer_error(&lexer_error),
            lexer_error.line, lexer_error.pos);
        return lexer_error.error_type;
    }

    close_log();

    return 0;
}
