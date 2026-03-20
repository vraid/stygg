#ifndef GUARD_DATA_READ
#define GUARD_DATA_READ

#include "core/objects.h"

char read_entry_atomic(object* obj);
object* read_entry_name(object* obj);
object* read_entry_procedure(object* obj);

object* read_table_entries(object* obj);

#endif

