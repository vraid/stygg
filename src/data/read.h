#ifndef GUARD_DATA_READ
#define GUARD_DATA_READ

#include "../core/objects.h"

char read_type_atomic(object* obj);
char read_type_opening_bracket(object* obj);
char read_type_closing_bracket(object* obj);
object* read_type_opening_string(object* obj);
object* read_type_closing_string(object* obj);
object* read_type_eval(object* obj);

char read_entry_atomic(object* obj);
object* read_entry_name(object* obj);
object* read_entry_procedure(object* obj);

object* read_table_whitespace(object* obj);
object* read_table_bracket_types(object* obj);
object* read_table_opening_brackets(object* obj);
object* read_table_closing_brackets(object* obj);
char read_table_key(object* obj);
object* read_table_entries(object* obj);

#endif
