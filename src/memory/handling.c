#include "handling.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/typedef.h"
#include "memory/types.h"
#include "memory/util.h"
#include "object/casting.h"
#include "object/size.h"
#include "collection/array.h"
#include "collection/list.h"
#include "util/ignore.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

memory_space empty_memory_space() {
    memory_space result = {loc_none, 0, 0, 0, NULL};
    return result;
}

void init_memory_space(memory_space* space, object_loc loc, bytecount size, char* begin) {
    if (begin != NULL) {
        memset(begin, 0, size);
    }
    space->loc = loc;
    space->used = 0;
    space->size = size;
    space->buffer = 0;
    space->begin = begin;
}

void realloc_memory_space(memory_space* space, object_loc loc, bytecount size) {
    free(space->begin);
    init_memory_space(space, loc, size, malloc(size));
}

static void move_object(object* to, object* from, bytecount size) {
    memcpy(to, from, size);
	to->loc = loc_heap;
	from->loc = loc_moved;
    from->type = type_none;
    from->forward_reference = to;
}

static void move_if_necessary(memory_space* space, object** obj, object_loc loc) {
    if ((*obj)->type >= type_count || (*obj)->loc > loc_count) {
        printf("bad object data at %p, type %u, loc %u\n", (void*)(*obj), (*obj)->type, (*obj)->loc);
    }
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

static void traverse_array(memory_space* space, object* obj, object_loc loc) {
    array* cast = to_array(obj);
    object** data = array_data(obj);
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
    object** data = array_data(cast->array);
    move_if_necessary(space, data+cast->index, loc);
}

static void traverse_list(memory_space* space, object* obj, object_loc loc) {
    list_type* cast = to_list(obj);
    move_if_necessary(space, &cast->first, loc);
    move_if_necessary(space, &cast->rest, loc);
}

static void traverse_hash_table(memory_space* space, object* obj, object_loc loc) {
    hash_table* cast = to_hash_table(obj);
    move_if_necessary(space, &cast->arrays, loc);
}

static void traverse_set(memory_space* space, object* obj, object_loc loc) {
    set_type* cast = to_set(obj);
    move_if_necessary(space, &cast->table, loc);
}

static void traverse_assoc(memory_space* space, object* obj, object_loc loc) {
    assoc_type* cast = to_assoc(obj);
    move_if_necessary(space, &cast->table, loc);
}

static void traverse_environment(memory_space* space, object* obj, object_loc loc) {
    environment* cast = to_environment(obj);
    move_if_necessary(space, &cast->values, loc);
    move_if_necessary(space, &cast->bindings, loc);
}

static void traverse_memory_request(memory_space* space, object* obj, object_loc loc) {
    ignore_3(space, obj, &loc);
    printf("traversing memory request, we should never arrive here\n");
}

static void traverse_function(memory_space* space, object* obj, object_loc loc) {
    primitive_function* cast = to_primitive_function(obj);
    move_if_necessary(space, &cast->name, loc);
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

static void traverse_lambda(memory_space* space, object* obj, object_loc loc) {
    lambda* cast = to_lambda(obj);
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
    table[type_array] = &traverse_array;
    table[type_array_link] = &traverse_array_link;
    table[type_array_element] = &traverse_array_element;
    table[type_list] = &traverse_list;
    table[type_hash_table] = &traverse_hash_table;
    table[type_set] = &traverse_set;
    table[type_assoc] = &traverse_assoc;
    table[type_environment] = &traverse_environment;
    table[type_memory_request] = &traverse_memory_request;
    table[type_primitive_function] = &traverse_function;
    table[type_transform_table] = &traverse_transform_table;
    table[type_proc_call] = &traverse_proc_call;
    table[type_continuation] = &traverse_continuation;
    table[type_continuation_call] = &traverse_continuation_call;
    table[type_error] = &traverse_error;
    table[type_lambda] = &traverse_lambda;
    table[type_string_stream] = &traverse_string_stream;
}

void move_living_objects(memory* memory, object** root, memory_size requirement, object_loc loc) {
    if (loc == loc_heap) {
        loc = loc_heap;
        bytecount min_size = bytecount_max(memory->stack->size, memory->heap->size);
        bytecount required_heap = bytecount_max(
            requirement.reserve,
            bytecount_max(
                memory->heap->used + memory->stack->used + requirement.main,
                (1 + memory->resize.limit_hit) * memory->heap->size));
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
            realloc_memory_space(memory->heap, loc_heap, new_size);
            realloc_memory_space(memory->reserve, loc_none, new_size);
        }
        memory->heap->loc = loc_heap;
        memory->reserve->loc = loc_none;
    }
    memory_space* space = memory->heap;
    bytecount next = space->used;
    
    // move the root
    move_if_necessary(space, root, loc);

    // traverse all moved objects
    while (next < space->used) {
        object* obj = (object*)(space->begin + next);
        (memory->traverse_table[obj->type])(space, obj, loc);
        next += object_size(obj);
    }
    
    memory->stack->used = 0;
    if (loc == loc_heap) {
        // resize heap at next heap gc when more than half of heap is in use
        memory->resize.limit_hit = 2 * space->used > space->size;
        memory->resize.last_used = space->used;
    }
}
