#ifndef GUARD_DATA_EXPRESSIONS
#define GUARD_DATA_EXPRESSIONS

#include "core/objects.h"
#include "core/structs.h"

bracket_type expression_brackets(object* obj);
syntax_type expression_syntax(object* obj);
object* expression_type(object* obj);
object* expression_value(object* obj);

#endif
