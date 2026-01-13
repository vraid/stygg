#include "loop.h"

#include "memory-handling.h"
#include "../core/definitions.h"
#include "../core/input.h"
#include "../core/memory.h"
#include "../core/objects.h"
#include "../data/primitives.h"
#include "../data/strings.h"
#include "../object/alloc.h"
#include "../object/casting.h"
#include "../sequence/array.h"
#include "../util/misc.h"

int main_loop(memory* memory, definitions* definitions, object** rootptr) {
    object* root = *rootptr;
    object* mutations = empty_obj(definitions);
    object** mutationptr = &mutations;
    while (1) {
        memory_size required_memory = {512, 0};
        switch (root->type) {
            case type_continuation_call: {
                break;
            }
            case type_proc_call: {
                break;
            }
            default:
                break;
        }

        *rootptr = root;
        bytecount gc_heap_req = bytecount_max(required_memory.heap, memory->resize_limit_hit ? memory->stack->used : 0);
        bytecount remaining_heap = remaining_memory(memory->heap);
        char clear_stack = remaining_memory(memory->stack) < required_memory.stack;
        char clear_heap = remaining_heap < bytecount_max(gc_heap_req, memory->stack->used + required_memory.stack);
        if (clear_heap) {
            memory_size gc_req = {required_memory.stack, gc_heap_req};
            move_living_objects(memory, rootptr, mutationptr, gc_req, location_heap);
        }
        else if (clear_stack) {
            move_living_objects(memory, rootptr, mutationptr , required_memory, location_stack);
        }
        root = *rootptr;

        switch (root->type) {
            case type_continuation_call: {
                continuation_call* call = to_continuation_call(root);
                continuation* cont = to_continuation(call->continuation);
                if (cont->discarding) {
                    root = cont->call;
                }
                else {
                    object* value = call->value;
                    proc_call* proc_call = to_proc_call(cont->call);
                    object* args = alloc_list(memory->stack, value, proc_call->arguments);
                    root = alloc_proc_call(memory->stack, proc_call->proc, args, proc_call->continuation);
                }
                break;
            }
            case type_proc_call: {
                proc_call* call = to_proc_call(root);
                proc_input input = {definitions, memory->stack, mutationptr, call->arguments, call->continuation};
                root = (primitive_proc(call->proc))(&input);
                break;
            }
            case type_error: {
                object* terminate = alloc_proc_call(memory->stack, terminate_obj(definitions), alloc_array_1(memory->stack, alloc_terminate(memory->stack, 1)), nothing_obj(definitions));
                object* terminate_cont = alloc_discarding_continuation(memory->stack, terminate);
                root = alloc_proc_call(memory->stack, print_obj(definitions), alloc_array_2(memory->stack, root, stdout_obj(definitions)), terminate_cont);
                break;
            }
            case type_terminate: {
                return to_terminate(root)->return_code;
            }
            default: {
                fprintf(stdout, "unknown type in main loop: %s\n", type_name(root->type));
                return 2;
            }
        }
    }
    return 0;
}
