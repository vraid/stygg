#ifndef GUARD_MAIN_MEMORY_HANDLING
#define GUARD_MAIN_MEMORY_HANDLING

#include <stddef.h>

#include "../core/memory.h"
#include "../core/objects.h"

memory_space empty_memory_space();
void init_memory_space_manual(memory_space* space, object_location location, bytecount size, char* begin);
void init_memory_space(memory_space* space, object_location location, bytecount size);
bytecount remaining_memory(memory_space* space);
void move_living_objects(memory* memory, object** root, object** mutations, memory_size requirement, object_location location);

#endif
