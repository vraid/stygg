#include "loop.h"

#include "core/definitions.h"
#include "core/objects.h"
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

object* main_loop(memory* mem, defs* def, object** rootptr) {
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

        *rootptr = root;
        char clear_stack = remaining_memory(stack) < required_memory.main;
        char clear_heap = clear_stack && remaining_memory(heap) < stack->used + required_memory.main;
        char resize_reserve = mem->reserve->size < required_memory.reserve;
        if (clear_heap) {
            memory_size gc_req = {required_memory.main < stack->size ? 0 : required_memory.main, required_memory.reserve};
            move_living_objects(mem, rootptr, gc_req, loc_heap);
        }
        else if (clear_stack) {
            move_living_objects(mem, rootptr, required_memory, loc_stack);
        }
        else if (resize_reserve) {
            resize_reserve = resize_reserve;
        }
        root = *rootptr;

        memory_space* area = required_memory.main > remaining_memory(stack) ? heap : stack;
        if (required_memory.main > remaining_memory(heap)) {
            printf("panic; not enough memory\n");
        }
        procmem pmem = {area, mem->reserve, mem->default_proc_req};
        switch (root->type) {
            case type_continuation_call: {
                continuation_call* call = to_continuation_call(root);
                continuation* cont = to_continuation(call->continuation);
                object* value = call->value;
                proc_call* proc_call = to_proc_call(cont->call);
                object* args = alloc_list(area, value, proc_call->arguments);
                root = alloc_proc_call(area, proc_call->proc, args, proc_call->continuation);
                break;
            }
            case type_proc_call: {
                bytecount current_memory = area->used;
                proc_call* call = to_proc_call(root);
                // printf("%s\n", to_primitive_proc(call->proc)->name);
                context context = {root, call->arguments, call->continuation};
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
            case type_error: {
                object* terminate = alloc_cont_proc_call_discarding(area, def, terminate_obj(def), alloc_array_1(area, alloc_terminate(area, 1, root)), nothing_obj(def));
                root = alloc_proc_call(area, print_obj(def), alloc_array_2(area, root, stdout_obj(def)), terminate);
                break;
            }
            default: {
                return root;
            }
        }
    }
    return root;
}
