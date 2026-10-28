#ifndef GUARD_MAIN_REPL
#define GUARD_MAIN_REPL

#include "core/structs.h"

typedef struct repl_objects {
    primitive_proc loop;
    primitive_proc read;
    primitive_proc eval;
    primitive_proc print;
    primitive_proc terminate;
    primitive_proc ret;
} repl_objects;

void init_repl_objects(repl_objects* result);

#endif
