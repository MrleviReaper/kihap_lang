#include "log.h"
#include "config.h"
#include "mem_allocator.h"
#include "frontend.h"

int main(int argc, char *argv[])
{
    restart_log();
    if (init_allocator())
    {
        LOG("ERROR: can not init memory allocator: there are few memory!");
        return 1;
    }

    const char *input_filename = argc > 1 ? argv[1] : DEFAULT_INPUT_FILE_NAME;

    int res = run_compiler_frontend(input_filename);

    free_all();
    close_log();

    return res;
}
