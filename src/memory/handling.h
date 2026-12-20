#ifndef GUARD_MEMORY_HANDLING
#define GUARD_MEMORY_HANDLING

#include "core/objects.h"
#include "core/typedef.h"
#include "memory/types.h"

memory_space empty_memory_space();
void init_memory_space(memory_space* space, object_loc loc, bytecount size, char* begin);
void realloc_memory_space(memory_space* space, object_loc loc, bytecount size);
void init_traversal_table(memory_traverse** table);
void move_if_necessary(memory_space* space, object** obj, object_loc loc);
void move_living_objects(memory* memory, object*** roots, uint root_count, memory_size requirement, object_loc loc);

#endif
