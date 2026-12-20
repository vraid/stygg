#include "loop.h"

#include "collection/list.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/type-names.h"
#include "core/typedef.h"
#include "data/primitives.h"
#include "data/strings.h"
#include "memory/handling.h"
#include "memory/types.h"
#include "memory/util.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "collection/destructure.h"
#include "collection/array.h"

#include <string.h>

object* main_loop(memory* mem, defs* def, object** rootptr) {
    char print = 0;
    char print_args = 1;
    object* trace = empty_list_obj(def);
    index_t current_depth = 0;
    object* root = *rootptr;
    memory_space* stack = mem->stack;
    memory_space* heap = mem->heap;
    while (1) {
        mem->reserve->used = 0;
        memory_size required_memory = {mem->default_proc_req, 0};
        char request_made = 0;
        if (root->type == type_memory_request) {
            memory_request* req = to_memory_request(root);
            required_memory = req->requested;
            request_made = 1;
            root = req->call;
        }

        char clear_stack = remaining_memory(stack) < required_memory.main;
        char clear_heap = clear_stack && remaining_memory(heap) < stack->used + required_memory.main;
        char resize_reserve = mem->reserve->size < required_memory.reserve;
        object** roots[2] = {&root, &trace};
        if (clear_heap) {
            memory_size gc_req = {required_memory.main < stack->size ? 0 : required_memory.main, required_memory.reserve};
            move_living_objects(mem, roots, 2, gc_req, loc_heap);
            heap = mem->heap;
        }
        else if (clear_stack) {
            move_living_objects(mem, roots, 2, required_memory, loc_stack);
        }
        else if (resize_reserve) {
            resize_reserve = resize_reserve;
        }
        root = *roots[0];
        trace = *roots[1];

        memory_space* area = required_memory.main > remaining_memory(stack) ? heap : stack;
        if (required_memory.main > remaining_memory(heap)) {
            printf("panic; not enough memory\n");
        }
        procmem pmem = {area, mem->reserve, mem->default_proc_req};
        switch (root->type) {
            case type_continuation_call: {
                continuation_call* call = to_continuation_call(root);
                continuation* cont = to_continuation(call->continuation);
                if (array_nth(0, list_first(trace)) == call->continuation) {
                    current_depth = to_index(array_nth(1, list_first(trace)))->value;
                    trace = list_rest(trace);
                }
                else {
                    printf("continuation call mismatch\n");
                }
                object* value = call->value;
                proc_call* proc_call = to_proc_call(cont->call);
                index_t insertion = cont->insertion;
                object* args = alloc_list(area, value, proc_call->arguments);
                if (insertion > 0) {
                    index_t arglength = sequence_length(proc_call->arguments);
                    object* source = alloc_array_uninitialised(area, arglength);
                    object** source_data = array_data(source);
                    copy_into(source_data, 0, proc_call->arguments);
                    object* target = alloc_array_uninitialised(area, arglength + 1);
                    object** target_data = array_data(target);
                    memcpy(target_data, source_data, insertion * sizeof(object*));
                    memcpy(target_data+insertion+1, source_data+insertion, (arglength-insertion) * sizeof(object*));
                    target_data[insertion] = value;
                    args = target;
                }
                root = alloc_proc_call(area, proc_call->proc, args, proc_call->continuation, proc_call->on_error);
                break;
            }
            case type_proc_call: {
                bytecount current_memory = area->used;
                proc_call* call = to_proc_call(root);
                if (print) {
                    for (index_t n = 0; n < current_depth; n++) {
                        printf("  ");
                    }
                    printf("%s", to_primitive_proc(call->proc)->name);
                    object* args = call->arguments;
                    while (print_args && !is_sequence_end(args)) {
                        sequence_split split = alloc_sequence_split(mem->reserve, def, args);
                        printf(" %s", type_name(split.first->type));
                        args = split.rest;
                    }
                    printf("\n");
                }
                if (!is_sequence_end(trace) && array_nth(0, list_first(trace)) == call->continuation) {
                }
                else {
                    trace = alloc_list(stack, alloc_array_2(stack, call->continuation, alloc_index(stack, current_depth)), trace);
                }
                current_depth += 1;
                context context = {root, call->arguments, call->continuation, call->on_error};
                root = (primitive_proc_proc(call->proc))(&pmem, def, &context);
                bytecount actual = area->used - current_memory;
                if (request_made && actual > required_memory.main) {
                    printf("faulty memory estimation: %s used %llu requested %llu\n", to_primitive_proc(call->proc)->name, actual, required_memory.main);
                }
                else if (request_made && required_memory.main > mem->default_proc_req && actual < required_memory.main) {
                    printf("pessimistic memory estimation: %s used %llu requested %llu\n", to_primitive_proc(call->proc)->name, actual, required_memory.main);
                }
                break;
            }
            default: {
                *rootptr = root;
                return root;
            }
        }
    }
}
