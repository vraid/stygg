#ifndef GUARD_CORE_INPUT
#define GUARD_CORE_INPUT

#include "definitions.h"
#include "memory.h"
#include "objects.h"

typedef struct proc_input {
    definitions* def;
    memory_space* stack;
    object** mutations;
    object* args;
    object* cont;
} proc_input;

#endif
