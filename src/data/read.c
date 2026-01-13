#include "read.h"

#include "../core/objects.h"
#include "../core/types.h"
#include "../object/casting.h"

char read_type_atomic(object* obj) {
    return to_read_type(obj)->atomic;
}

char read_type_opening_bracket(object* obj) {
    return to_read_type(obj)->opening_bracket;
}

char read_type_closing_bracket(object* obj) {
    return to_read_type(obj)->closing_bracket;
}

object* read_type_opening_string(object* obj) {
    return to_read_type(obj)->opening_string;
}

object* read_type_closing_string(object* obj) {
    return to_read_type(obj)->closing_string;
}

object* read_type_eval(object* obj)
 {
    return to_read_type(obj)->eval;
}

char read_entry_atomic(object* obj) {
    return to_read_entry(obj)->atomic;
}

object* read_entry_name(object* obj) {
    return to_read_entry(obj)->name;
}

object* read_entry_procedure(object* obj) {
    return to_read_entry(obj)->procedure;
}

object* read_table_whitespace(object* obj) {
    return to_read_table(obj)->whitespace;
}

object* read_table_bracket_types(object* obj) {
    return to_read_table(obj)->bracket_types;
}

object* read_table_opening_brackets(object* obj) {
    return to_read_table(obj)->opening_brackets;
}

object* read_table_closing_brackets(object* obj) {
    return to_read_table(obj)->closing_brackets;
}

char read_table_key(object* obj) {
    return to_read_table(obj)->key;
}

object* read_table_entries(object* obj) {
    return to_read_table(obj)->entries;
}
