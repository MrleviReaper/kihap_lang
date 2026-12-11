#ifndef LEXER_H
#define LEXER_H

#include <stddef.h>

static const char *LEXER_OPS_KEYWORDS[] = {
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
    "чарёт",              // scanf
    "кюнэ",               // printf
};

const char OPS_DEVIDER = ';';
const char ARGS_DEVIDER = ',';
const char LEFT_BRACKET = '<';
const char RIGHT_BRACKET = '>';
const char END_TERMINATOR = '$';

enum Operators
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
};

static const char *STR_LEXER_ERRORS[] = {
    "LE_OK",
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

struct Token *get_tokens_from_file(const char *filename, struct SymbolTable *symbol_table, size_t *count,
                                   struct LexerError *error);

void dump_tokens(struct Token *tokens, size_t count, struct SymbolTable *symbol_table);
void dump_token(struct Token *token, struct SymbolTable *symbol_table);

const char *get_str_operator(enum Operators op);
const char *get_str_token_type(struct Token *token);
const char *get_str_lexer_error(struct LexerError *error);

#endif
