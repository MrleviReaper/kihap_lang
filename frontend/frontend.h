#ifndef FRONTEND_H
#define FRONTEND_H

int run_compiler_frontend(const char *input_filename, const char *output_file_name);
int dump_ast_to_file(const char *filename,
                     struct BinTree *ast,
                     struct NamesTable *names_table);

#endif // FRONTEND_H
