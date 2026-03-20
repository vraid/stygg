#ifndef GUARD_MEMORY_HANDLING
#define GUARD_MEMORY_HANDLING

#include "core/objects.h"
#include "core/typedef.h"
#include "memory/types.h"

memory_space empty_memory_space();
void init_memory_space_manual(memory_space* space, object_loc loc, bytecount size, char* begin);
void init_memory_space(memory_space* space, object_loc loc, bytecount size);
void init_traversal_table(memory_traverse** table);
bytecount remaining_memory(memory_space* space);
void move_living_objects(memory* memory, object** root, memory_size requirement, object_loc loc);

#endif
