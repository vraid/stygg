#include "memory-handling.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "../core/definitions.h"
#include "../core/memory.h"
#include "../core/objects.h"
#include "../object/casting.h"
#include "../object/size.h"
#include "../sequence/array.h"
#include "../sequence/generic.h"
#include "../sequence/list.h"
#include "../util/misc.h"

bytecount remaining_memory(memory_space* space) {
    return space->size - space->used;
}

memory_space empty_memory_space() {
    memory_space result = {location_none, 0, 0, NULL};
    return result;
}

void init_memory_space_manual(memory_space* space, object_location location, bytecount size, char* begin) {
    space->location = location;
    space->used = 0;
    space->size = size;
    space->begin = begin;
}

void init_memory_space(memory_space* space, object_location location, bytecount size) {
    free(space->begin);
    init_memory_space_manual(space, location, size, malloc(size));
}

static void move_object(object* to, object* from, bytecount size) {
    memcpy(to, from, size);
	to->location = location_heap;
	from->location = location_moved;
    from->type = type_none;
    from->forward_reference = to;
}

static void move_if_necessary(memory_space* space, object** obj, object_location location) {
	if ((*obj)->location <= location) {
        bytecount size = object_size(*obj);
        object* target = (object*)(space->begin + space->used);
		move_object(target, *obj, size);
        space->used += size;
	}
	
	if ((*obj)->location == location_moved) {
	    // update the external pointer
		*obj = (*obj)->forward_reference;
	}
}

static void traverse_nothing(memory_space* space, object* obj, object_location location) {
    suppress_warning(space);
    suppress_warning(obj);
    suppress_warning(&location);
}

static void traverse_syntax(memory_space* space, object* obj, object_location location) {
    syntax* cast = to_syntax(obj);
    move_if_necessary(space, &cast->read_type, location);
	move_if_necessary(space, &cast->value, location);
}

static void traverse_read_type(memory_space* space, object* obj, object_location location) {
    read_type* cast = to_read_type(obj);
    move_if_necessary(space, &cast->opening_string, location);
    move_if_necessary(space, &cast->closing_string, location);
    move_if_necessary(space, &cast->eval, location);
}

static void traverse_read_entry(memory_space* space, object* obj, object_location location) {
    read_entry* cast = to_read_entry(obj);
    move_if_necessary(space, &cast->name, location);
    move_if_necessary(space, &cast->procedure, location);
}

static void traverse_read_table(memory_space* space, object* obj, object_location location) {
    read_table* cast = to_read_table(obj);
    move_if_necessary(space, &cast->whitespace, location);
    move_if_necessary(space, &cast->bracket_types, location);
    move_if_necessary(space, &cast->opening_brackets, location);
    move_if_necessary(space, &cast->closing_brackets, location);
    move_if_necessary(space, &cast->entries, location);
}

static void traverse_symbol(memory_space* space, object* obj, object_location location) {
    symbol* cast = to_symbol(obj);
	move_if_necessary(space, &cast->name, location);
}

static void traverse_array_internal(memory_space* space, object* obj, object_location location) {
    array_internal* cast = to_array_internal(obj);
    object** data = array_internal_data(obj);
    for (bytecount n = 0; n < cast->length; n++) {
        move_if_necessary(space, data+n, location);
    }
}

static void traverse_array_link(memory_space* space, object* obj, object_location location) {
    array_link* cast = to_array_link(obj);
    move_if_necessary(space, &cast->array, location);
}

static void traverse_array_element(memory_space* space, object* obj, object_location location) {
    array_element* cast = to_array_element(obj);
    move_if_necessary(space, &cast->array, location);
    object** data = array_internal_data(cast->array);
    move_if_necessary(space, data+cast->index, location);
}

static void traverse_list(memory_space* space, object* obj, object_location location) {
    list* cast = to_list(obj);
    move_if_necessary(space, &cast->first, location);
    move_if_necessary(space, &cast->rest, location);
}

static void traverse_binding(memory_space* space, object* obj, object_location location) {
    binding* cast = to_binding(obj);
    move_if_necessary(space, &cast->name, location);
    move_if_necessary(space, &cast->value, location);
}

static void traverse_environment(memory_space* space, object* obj, object_location location) {
    environment* cast = to_environment(obj);
    move_if_necessary(space, &cast->bindings, location);
}

static void traverse_primitive_function(memory_space* space, object* obj, object_location location) {
    primitive_function* cast = to_primitive_function(obj);
    move_if_necessary(space, &cast->procedure, location);
}

static void traverse_primitive_syntax(memory_space* space, object* obj, object_location location) {
    primitive_syntax* cast = to_primitive_syntax(obj);
    move_if_necessary(space, &cast->procedure, location);
}

static void traverse_proc_call(memory_space* space, object* obj, object_location location) {
    proc_call* cast = to_proc_call(obj);
    move_if_necessary(space, &cast->proc, location);
    move_if_necessary(space, &cast->arguments, location);
    move_if_necessary(space, &cast->continuation, location);
}

static void traverse_continuation(memory_space* space, object* obj, object_location location) {
    continuation* cast = to_continuation(obj);
    move_if_necessary(space, &cast->call, location);
}

static void traverse_continuation_call(memory_space* space, object* obj, object_location location) {
    continuation_call* cast = to_continuation_call(obj);
    move_if_necessary(space, &cast->continuation, location);
    move_if_necessary(space, &cast->value, location);
}

static void traverse_error(memory_space* space, object* obj, object_location location) {
    error* cast = to_error(obj);
    move_if_necessary(space, &cast->message, location);
}

static void traverse_function(memory_space* space, object* obj, object_location location) {
    function* cast = to_function(obj);
    move_if_necessary(space, &cast->environment, location);
    move_if_necessary(space, &cast->parameters, location);
    move_if_necessary(space, &cast->body, location);
}

static void traverse_string_stream(memory_space* space, object* obj, object_location location) {
    string_stream* cast = to_string_stream(obj);
    move_if_necessary(space, &cast->string, location);
}

static void traverse_object(memory_space* space, object* obj, object_location location) {
    switch (obj->type) {
        case type_syntax: {
            traverse_syntax(space, obj, location);
            break;
        }
        case type_read_type: {
            traverse_read_type(space, obj, location);
            break;
        }
        case type_read_entry: {
            traverse_read_entry(space, obj, location);
            break;
        }
        case type_read_table: {
            traverse_read_table(space, obj, location);
            break;
        }
        case type_symbol: {
            traverse_symbol(space, obj, location);
            break;
        }
        case type_array_internal: {
            traverse_array_internal(space, obj, location);
            break;
        }
        case type_array_link: {
            traverse_array_link(space, obj, location);
            break;
        }
        case type_array_element: {
            traverse_array_element(space, obj, location);
            break;
        }
        case type_list: {
            traverse_list(space, obj, location);
            break;
        }
        case type_binding: {
            traverse_binding(space, obj, location);
            break;
        }
        case type_environment: {
            traverse_environment(space, obj, location);
            break;
        }
        case type_primitive_function: {
            traverse_primitive_function(space, obj, location);
            break;
        }
        case type_primitive_syntax: {
            traverse_primitive_syntax(space, obj, location);
            break;
        }
        case type_proc_call: {
            traverse_proc_call(space, obj, location);
            break;
        }
        case type_continuation: {
            traverse_continuation(space, obj, location);
            break;
        }
        case type_continuation_call: {
            traverse_continuation_call(space, obj, location);
            break;
        }
        case type_error: {
            traverse_error(space, obj, location);
            break;
        }
        case type_function: {
            traverse_function(space, obj, location);
            break;
        }
        case type_string_stream : {
            traverse_string_stream(space, obj, location);
            break;
        }
        case type_boolean:
        case type_string:
        case type_empty:
        case type_primitive_procedure:
        case type_file_stream:
        case type_terminate:
        case type_none:
        case type_count: traverse_nothing(space, obj, location);
    }
}

void move_living_objects(memory* memory, object** root, object** mutations, memory_size requirement, object_location location) {
    if (location == location_heap) {
        location = location_heap;
        bytecount min_size = bytecount_max(memory->stack->size, memory->heap->size);
        bytecount required_heap = bytecount_max((1 + memory->resize_limit_hit) * min_size, memory->stack->used + memory->heap->used);
        bytecount new_size = min_size;
        while (new_size < required_heap) {
            new_size *= 2;
        }
        // swap heap with reserve, and resize new heap if necessary
        memory_space* tmp = memory->reserve;
        memory->reserve = memory->heap;
        memory->heap = tmp;
        memory->heap->used = 0;
        if (new_size > memory->heap->size) {
            init_memory_space(memory->heap, location_heap, new_size);
        }
    }
    memory_space* space = memory->heap;
    bytecount next = space->used;
    // begin by moving the root
    move_if_necessary(space, root, location);
    // traverse mutated objects
    {
        while (!is_sequence_end(*mutations)) {
            object* first = list_first(*mutations);
            traverse_object(space, first, location);
            *mutations = list_rest(*mutations);
        }
    }

    // traverse all moved objects
    while (next < space->used) {
        object* obj = (object*)(space->begin + next);
        traverse_object(space, obj, location);
        next += object_size(obj);
    }

    if (requirement.stack > memory->stack->size) {
        bytecount new_size = memory->stack->size;
        while (new_size < requirement.stack) {
            new_size *= 2;
        }
        init_memory_space(memory->stack, location_stack, new_size);
    }
    else {
        memory->stack->used = 0;
    }
    if (location == location_heap) {
        // resize heap at next heap gc when more than half of heap is in use
        memory->resize_limit_hit = 2 * space->used > space->size;
    }
}
