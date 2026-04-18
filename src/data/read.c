#include "read.h"

#include "core/objects.h"
#include "core/structs.h"
#include "object/casting.h"

char read_entry_atomic(object* obj) {
    return to_read_entry(obj)->atomic;
}

object* read_entry_name(object* obj) {
    return to_read_entry(obj)->name;
}

object* read_entry_procedure(object* obj) {
    return to_read_entry(obj)->procedure;
}

object* read_table_entries(object* obj) {
    return to_read_table(obj)->entries;
}
