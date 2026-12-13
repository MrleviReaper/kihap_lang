#ifndef PARSER_MESSAGES_H
#define PARSER_MESSAGES_H

void dublicate_message(struct ParserData *data, int name_id);
void name_not_found_message(struct ParserData *data, int name_id);
void main_function_cant_have_args();

#endif // PARSER_MESSAGES_H