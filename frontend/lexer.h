#ifndef LEXER_H
#define LEXER_H

#include <stddef.h>
#include <stdint.h>

const size_t KEYWORDS_COUNT = 23;

static const char *LEXER_OPS_KEYWORDS[KEYWORDS_COUNT] = {
    "сурёнсэн",           // var x
    "соги",               // x = 10
    "ап-чаги",            // +
    "твит-чаги",          // -
    "хорео-чаги",         // '*'
    "нэрио-чаги",         // '/'
    "титура-хорео-чаги",  // sqrt
    "ольгуль-маки",       // '>'
    "аре-маки",           // '<'
    "момнтон-ан-маки",    // ==
    "момнтон-бакат-маки", // !=
    "сиджак",             // { - начало блока
    "кыман",              // } - конец блока
    "чаги",               // if
    "маки",               // else
    "керуги",             // while
    "кальё",              // break
    "пхумсэ",             // func ...
    "чумби",              // func f params a, b
    "паро",               // return
    "кихап",              // call f ...
    "чарёт",              // scanf
    "кюнэ",               // printf
};

#define GENERATE_OPS_KEYWORDS_LENGTH_ARR()                                    \
    {                                                                         \
        static int was_kwl_arr_inited = 0;                                    \
        if (!was_kwl_arr_inited)                                              \
        {                                                                     \
            for (size_t i = 0; i < KEYWORDS_COUNT; i++)                       \
            {                                                                 \
                LEXER_OPS_KEYWORDS_LENGTH[i] = strlen(LEXER_OPS_KEYWORDS[i]); \
            }                                                                 \
            was_kwl_arr_inited = 1;                                           \
        }                                                                     \
    }

const char OPS_DEVIDER = ';';
const char ARGS_DEVIDER = ',';
const char LEFT_BRACKET = '<';
const char RIGHT_BRACKET = '>';
const char END_TERMINATOR = '$';

enum LexerOperators
{
    OP_VAR,
    OP_ASSIGN,
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
    OP_SQRT,
    OP_GT,
    OP_LT,
    OP_EQ,
    OP_NEQ,
    OP_START_BLOCK,
    OP_END_BLOCK,
    OP_IF,
    OP_ELSE,
    OP_WHILE,
    OP_BREAK,
    OP_FUNC,
    OP_FUNC_ARGS,
    OP_RET,
    OP_CALL,
    OP_INPUT,
    OP_OUTPUT,
    OP_DEVIDER,
    OP_ARGS_DEVIDER,
    OP_LEFT_BRACKET,
    OP_RIGHT_BRACKET,
    OP_END,
};

static const char *STR_OPERATORS[] = {
    "var",
    "=",
    "+",
    "-",
    "*",
    "/",
    "sqrt",
    ">",
    "<",
    "==",
    "!=",
    "{",
    "}",
    "if",
    "else",
    "while",
    "break",
    "func",
    "args",
    "return",
    "call",
    "input",
    "output",
    ";",
    ",",
    "(",
    ")",
    "$",
};

enum TokenTypes
{
    TT_NUM,
    TT_ID,
    TT_OP,
};

static const char *STR_TOKEN_TYPES[] = {
    "TT_NUM",
    "TT_ID",
    "TT_OP",
};

enum LexerErrorTypes
{
    LE_OK,
    LE_CANT_READ_FILE,
    LE_UNDEFINED_SYMB,
    LE_MEMORY_ALLOCATION_ERROR,
};

static const char *STR_LEXER_ERRORS[] = {
    "LE_OK",
    "LE_CANT_READ_FILE",
    "LE_UNDEFINED_SYMB",
    "LE_MEMORY_ALLOCATION_ERROR",
};

struct LexerError
{
    unsigned line;
    unsigned pos;
    enum LexerErrorTypes error_type;
};

struct Token
{
    enum TokenTypes token_type;
    int data;
    unsigned line;
    unsigned pos;
};

struct Symbol
{
    const char *name;
    int id;
};

struct SymbolTable
{
    struct Symbol *table;
    size_t length;
};

const size_t MAX_TOKENS_COUNT = 1000;
const size_t MAX_SYMBOLS_COUNT = 100;

const uint32_t UTF8_UNKNOWN_SYMB = 0xFFFD;

struct Token *get_tokens_from_file(const char *filename, struct SymbolTable *symbol_table, size_t *count,
                                   struct LexerError *error);

struct Symbol get_symbol_by_id(struct SymbolTable *symbol_table, int id);
void free_symb_table(struct SymbolTable *symb_table);

void dump_tokens(struct Token *tokens, size_t count, struct SymbolTable *symbol_table);
void dump_token(struct Token *token, struct SymbolTable *symbol_table);

const char *get_str_operator(enum LexerOperators op);
const char *get_str_token_type(struct Token *token);
const char *get_str_lexer_error(struct LexerError *error);

#endif
