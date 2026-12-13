#include "parser_messages.h"
#include <assert.h>
#include "log.h"
#include "lexer.h"
#include "parser.h"

void dublicate_message(struct ParserData *data, int name_id)
{
    assert(data);

    LOG("Error: name %s already exists in this scope", get_name_by_id(data->names_table, name_id).name);
}

void name_not_found_message(struct ParserData *data, int name_id)
{
    assert(data);

    LOG("Error: name %s not found", get_name_by_id(data->names_table, name_id).name);
}

void main_function_cant_have_args()
{
    LOG("Error: last function will be using as an entry point to program and cant have any arguments!");
}
