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
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "sequence/array.h"

return_code main_loop(memory* mem, def* def, object** rootptr) {
    object* root = *rootptr;
    while (1) {
        memory_size required_memory = default_memory_req(def);
        switch (root->type) {
            case type_continuation_call: {
                break;
            }
            case type_proc_call: {
                proc_call* call = to_proc_call(root);
                memory_req_signature* memory_req = to_primitive_proc(call->proc)->memory_req;
                required_memory = memory_req(mem, def, call->arguments);
                break;
            }
            default:
                break;
        }

        *rootptr = root;
        bytecount gc_heap_req = bytecount_max(required_memory.heap, mem->resize_limit_hit ? mem->stack->used : 0);
        bytecount remaining_heap = remaining_memory(mem->heap);
        char clear_stack = remaining_memory(mem->stack) < required_memory.stack;
        char clear_heap = remaining_heap < bytecount_max(gc_heap_req, mem->stack->used + required_memory.stack);
        if (clear_heap) {
            memory_size gc_req = {required_memory.stack, gc_heap_req, 0};
            move_living_objects(mem, rootptr, gc_req, loc_heap);
        }
        else if (clear_stack) {
            move_living_objects(mem, rootptr , required_memory, loc_stack);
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
                    object* args = alloc_list(mem->stack, value, proc_call->arguments);
                    root = alloc_proc_call(mem->stack, proc_call->proc, args, proc_call->continuation);
                }
                break;
            }
            case type_proc_call: {
                proc_call* call = to_proc_call(root);
                root = (primitive_proc_proc(call->proc))(mem, def, call->arguments, call->continuation);
                break;
            }
            case type_error: {
                object* terminate = alloc_proc_call(mem->stack, terminate_obj(def), alloc_seq_1(mem->stack, def, alloc_terminate(mem->stack, 1, root)), nothing_obj(def));
                object* terminate_cont = alloc_discarding_continuation(mem->stack, terminate);
                root = alloc_proc_call(mem->stack, print_obj(def), alloc_seq_2(mem->stack, def, root, stdout_obj(def)), terminate_cont);
                break;
            }
            case type_terminate: {
                terminate* terminate = to_terminate(root);
                *rootptr = terminate->value;
                return terminate->return_code;
            }
            default: {
                return return_code_none;
            }
        }
    }
    return return_code_none;
}
