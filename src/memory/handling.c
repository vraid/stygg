#include "handling.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/typedef.h"
#include "memory/types.h"
#include "memory/util.h"
#include "object/casting.h"
#include "object/size.h"
#include "sequence/array.h"
#include "sequence/generic.h"
#include "sequence/list.h"
#include "util/ignore.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

bytecount remaining_memory(memory_space* space) {
    return space->size - space->used;
}

memory_space empty_memory_space() {
    memory_space result = {loc_none, 0, 0, NULL};
    return result;
}

void init_memory_space_manual(memory_space* space, object_loc loc, bytecount size, char* begin) {
    space->loc = loc;
    space->used = 0;
    space->size = size;
    space->begin = begin;
}

void init_memory_space(memory_space* space, object_loc loc, bytecount size) {
    free(space->begin);
    init_memory_space_manual(space, loc, size, malloc(size));
}

static void move_object(object* to, object* from, bytecount size) {
    memcpy(to, from, size);
	to->loc = loc_heap;
	from->loc = loc_moved;
    from->type = type_none;
    from->forward_reference = to;
}

static void move_if_necessary(memory_space* space, object** obj, object_loc loc) {
	if ((*obj)->loc <= loc) {
        bytecount size = object_size(*obj);
        object* target = (object*)(space->begin + space->used);
		move_object(target, *obj, size);
        space->used += size;
	}
	
	if ((*obj)->loc == loc_moved) {
	    // update the external pointer
		*obj = (*obj)->forward_reference;
	}
}

static void traverse_nothing(memory_space* space, object* obj, object_loc loc) {
    ignore_3(space, obj, &loc);
}

static void traverse_expression(memory_space* space, object* obj, object_loc loc) {
    expression* cast = to_expression(obj);
	move_if_necessary(space, &cast->value, loc);
}

static void traverse_read_entry(memory_space* space, object* obj, object_loc loc) {
    read_entry* cast = to_read_entry(obj);
    move_if_necessary(space, &cast->name, loc);
    move_if_necessary(space, &cast->procedure, loc);
}

static void traverse_read_table(memory_space* space, object* obj, object_loc loc) {
    read_table* cast = to_read_table(obj);
    move_if_necessary(space, &cast->entries, loc);
}

static void traverse_symbol(memory_space* space, object* obj, object_loc loc) {
    symbol_type* cast = to_symbol(obj);
	move_if_necessary(space, &cast->name, loc);
}

static void traverse_array_internal(memory_space* space, object* obj, object_loc loc) {
    array_internal* cast = to_array_internal(obj);
    object** data = array_internal_data(obj);
    for (bytecount n = 0; n < cast->length; n++) {
        move_if_necessary(space, data+n, loc);
    }
}

static void traverse_array_link(memory_space* space, object* obj, object_loc loc) {
    array_link* cast = to_array_link(obj);
    move_if_necessary(space, &cast->array, loc);
}

static void traverse_array_element(memory_space* space, object* obj, object_loc loc) {
    array_element* cast = to_array_element(obj);
    move_if_necessary(space, &cast->array, loc);
    object** data = array_internal_data(cast->array);
    move_if_necessary(space, data+cast->index, loc);
}

static void traverse_list(memory_space* space, object* obj, object_loc loc) {
    list_type* cast = to_list(obj);
    move_if_necessary(space, &cast->first, loc);
    move_if_necessary(space, &cast->rest, loc);
}

static void traverse_set(memory_space* space, object* obj, object_loc loc) {
    set_type* cast = to_set(obj);
    move_if_necessary(space, &cast->array, loc);
}

static void traverse_binding(memory_space* space, object* obj, object_loc loc) {
    binding* cast = to_binding(obj);
    move_if_necessary(space, &cast->name, loc);
    move_if_necessary(space, &cast->value, loc);
}

static void traverse_environment(memory_space* space, object* obj, object_loc loc) {
    environment* cast = to_environment(obj);
    move_if_necessary(space, &cast->bindings, loc);
}

static void traverse_primitive_function(memory_space* space, object* obj, object_loc loc) {
    primitive_function* cast = to_primitive_function(obj);
    move_if_necessary(space, &cast->procedure, loc);
}

static void traverse_transform_table(memory_space* space, object* obj, object_loc loc) {
    transform_table* cast = to_transform_table(obj);
    for (syntax_type type = 0; type < syntax_count; type++) {
        move_if_necessary(space, &cast->syntax[type], loc);
    }
}

static void traverse_proc_call(memory_space* space, object* obj, object_loc loc) {
    proc_call* cast = to_proc_call(obj);
    move_if_necessary(space, &cast->proc, loc);
    move_if_necessary(space, &cast->arguments, loc);
    move_if_necessary(space, &cast->continuation, loc);
}

static void traverse_continuation(memory_space* space, object* obj, object_loc loc) {
    continuation* cast = to_continuation(obj);
    move_if_necessary(space, &cast->call, loc);
}

static void traverse_continuation_call(memory_space* space, object* obj, object_loc loc) {
    continuation_call* cast = to_continuation_call(obj);
    move_if_necessary(space, &cast->continuation, loc);
    move_if_necessary(space, &cast->value, loc);
}

static void traverse_error(memory_space* space, object* obj, object_loc loc) {
    error* cast = to_error(obj);
    move_if_necessary(space, &cast->message, loc);
}

static void traverse_function(memory_space* space, object* obj, object_loc loc) {
    function* cast = to_function(obj);
    move_if_necessary(space, &cast->environment, loc);
    move_if_necessary(space, &cast->parameters, loc);
    move_if_necessary(space, &cast->body, loc);
}

static void traverse_string_stream(memory_space* space, object* obj, object_loc loc) {
    string_stream* cast = to_string_stream(obj);
    move_if_necessary(space, &cast->string, loc);
}

void init_traversal_table(memory_traverse** table) {
    for (object_type type = 0; type < type_count; type++) {
        table[type] = &traverse_nothing;
    }
    table[type_expression] = &traverse_expression;
    table[type_read_entry] = &traverse_read_entry;
    table[type_read_table] = &traverse_read_table;
    table[type_symbol] = &traverse_symbol;
    table[type_array_internal] = &traverse_array_internal;
    table[type_array_link] = &traverse_array_link;
    table[type_array_element] = &traverse_array_element;
    table[type_list] = &traverse_list;
    table[type_set] = &traverse_set;
    table[type_binding] = &traverse_binding;
    table[type_environment] = &traverse_environment;
    table[type_primitive_function] = &traverse_primitive_function;
    table[type_transform_table] = &traverse_transform_table;
    table[type_proc_call] = &traverse_proc_call;
    table[type_continuation] = &traverse_continuation;
    table[type_continuation_call] = &traverse_continuation_call;
    table[type_error] = &traverse_error;
    table[type_function] = &traverse_function;
    table[type_string_stream] = &traverse_string_stream;
}

void move_living_objects(memory* memory, object** root, memory_size requirement, object_loc loc) {
    if (loc == loc_heap) {
        loc = loc_heap;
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
            init_memory_space(memory->heap, loc_heap, new_size);
        }
    }
    memory_space* space = memory->heap;
    bytecount next = space->used;
    // traverse mutated objects
    {
        object* mutations = memory->heap_mutations;
        while (!is_sequence_end(mutations)) {
            object* first = list_first(mutations);
            (memory->traverse_table[first->type])(space, first, loc);
            mutations = list_rest(mutations);
        }
        memory->heap_mutations = mutations;
    }
    // move the root and empty mutations
    move_if_necessary(space, root, loc);
    move_if_necessary(space, &memory->heap_mutations, loc);

    // traverse all moved objects
    while (next < space->used) {
        object* obj = (object*)(space->begin + next);
        (memory->traverse_table[obj->type])(space, obj, loc);
        next += object_size(obj);
    }

    if (requirement.stack > memory->stack->size) {
        bytecount new_size = memory->stack->size;
        while (new_size < requirement.stack) {
            new_size *= 2;
        }
        init_memory_space(memory->stack, loc_stack, new_size);
    }
    else {
        memory->stack->used = 0;
    }
    if (loc == loc_heap) {
        // resize heap at next heap gc when more than half of heap is in use
        memory->resize_limit_hit = 2 * space->used > space->size;
    }
}
