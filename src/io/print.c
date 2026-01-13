#include "print.h"

#include <stdio.h>

#include "../core/definitions.h"
#include "../core/input.h"
#include "../core/objects.h"
#include "../data/atomic.h"
#include "../data/read.h"
#include "../data/streams.h"
#include "../data/strings.h"
#include "../data/symbols.h"
#include "../data/syntax.h"
#include "../object/alloc.h"
#include "../object/casting.h"
#include "../object/init.h"
#include "../sequence/destructure.h"
#include "../sequence/generic.h"
#include "../sequence/types.h"

static object* print_proc(proc_input* input) {
    object* a;
    object* stream;
    destructure_2(input->args, &a, &stream);
    return alloc_proc_call(input->stack, print_by_type_obj(input->def, a->type), input->args, input->cont);
}

static object* print_c_string(proc_input* input) {
    object* a;
    object* stream;
    destructure_2(input->args, &a, &stream);
    fprintf(file_stream_file(stream), "%s", string_value(a));
    return alloc_continuation_call(input->stack, input->cont, nothing_obj(input->def));
}

static object* print_nothing(proc_input* input) {
    object* a;
    object* stream;
    destructure_2(input->args, &a, &stream);
    fprintf(file_stream_file(stream), "print not implemented for type: %s\n", type_name(a->type));
    return alloc_continuation_call(input->stack, input->cont, nothing_obj(input->def));
}

static object* print_boolean(proc_input* input) {
    object* a;
    object* stream;
    destructure_2(input->args, &a, &stream);
    fprintf(file_stream_file(stream), boolean_value(a) ? "#t" : "#f");
    return alloc_continuation_call(input->stack, input->cont, nothing_obj(input->def));
}

static object* print_string(proc_input* input) {
    object* a;
    object* stream;
    destructure_2(input->args, &a, &stream);
    fprintf(file_stream_file(stream), "\"%s\"", string_value(a));
    return alloc_continuation_call(input->stack, input->cont, nothing_obj(input->def));
}

static object* print_symbol(proc_input* input) {
    object* a;
    object* stream;
    destructure_2(input->args, &a, &stream);
    fprintf(file_stream_file(stream), "%s", string_value(symbol_name(a)));
    return alloc_continuation_call(input->stack, input->cont, nothing_obj(input->def));
}

static object* print_error(proc_input* input) {
    object* a;
    object* stream;
    destructure_2(input->args, &a, &stream);
    fprintf(file_stream_file(stream), "error: ");
    object* nl_call = alloc_proc_call(input->stack, print_string_obj(input->def), alloc_array_2(input->stack, alloc_string(input->stack, "\n"), stream), input->cont);
    object* nl_cont = alloc_discarding_continuation(input->stack, nl_call);
    return alloc_proc_call(input->stack, print_obj(input->def), alloc_array_2(input->stack, to_error(a)->message, stream), nl_cont);
}

static object* print_empty(proc_input* input) {
    object* a;
    object* stream;
    destructure_2(input->args, &a, &stream);
    fprintf(file_stream_file(stream), "[]");
    return alloc_continuation_call(input->stack, input->cont, nothing_obj(input->def));
}

static object* print_nonempty_sequence(proc_input* input) {
    object* open;
    object* close;
    object* a;
    object* stream;
    destructure_4(input->args, &open, &close, &a, &stream);
    object* end_call = alloc_proc_call(input->stack, print_string_obj(input->def), alloc_array_2(input->stack, close, stream), input->cont);
    object* end_cont = alloc_discarding_continuation(input->stack, end_call);

    object* element_call = alloc_proc_call(input->stack, print_sequence_element_obj(input->def), alloc_array_2(input->stack, a, stream), end_cont);
    object* element_cont = alloc_discarding_continuation(input->stack, element_call);

    return alloc_proc_call(input->stack, print_string_obj(input->def), alloc_array_2(input->stack, open, stream), element_cont);
}

static object* print_value_sequence(proc_input* input) {
    object* a;
    object* stream;
    destructure_2(input->args, &a, &stream);
    object* open = alloc_string(input->stack, "[");
    object* close = alloc_string(input->stack, "]");
    return alloc_proc_call(input->stack, print_sequence_obj(input->def), alloc_array_4(input->stack, open, close, a, stream), input->cont);
}

static object* print_syntax(proc_input* input) {
    object* stx;
    object* stream;
    destructure_2(input->args, &stx, &stream);
    object* a = syntax_value(stx);
    fprintf(file_stream_file(stream), "(§ ");
    object* end_call = alloc_proc_call(input->stack, print_string_obj(input->def), alloc_array_2(input->stack, alloc_string(input->stack, ")"), stream), input->cont);
    object* end_cont = alloc_discarding_continuation(input->stack, end_call);
    return alloc_proc_call(input->stack, print_syntax_by_type_obj(input->def, a->type), input->args, end_cont);
}

static object* print_syntax_nothing(proc_input* input) {
    object* stx;
    object* stream;
    destructure_2(input->args, &stx, &stream);
    object* a = syntax_value(stx);
    fprintf(file_stream_file(stream), "print not implemented for type: %s\n", type_name(a->type));
    return alloc_continuation_call(input->stack, input->cont, nothing_obj(input->def));
}

static object* print_syntax_boolean(proc_input* input) {
    object* stx;
    object* stream;
    destructure_2(input->args, &stx, &stream);
    object* a = syntax_value(stx);
    fprintf(file_stream_file(stream), boolean_value(a) ? "#t" : "#f");
    return alloc_continuation_call(input->stack, input->cont, nothing_obj(input->def));
}

static object* print_syntax_string(proc_input* input) {
    object* stx;
    object* stream;
    destructure_2(input->args, &stx, &stream);
    object* a = syntax_value(stx);
    fprintf(file_stream_file(stream), "\"%s\"", string_value(a));
    return alloc_continuation_call(input->stack, input->cont, nothing_obj(input->def));
}

static object* print_syntax_symbol(proc_input* input) {
    object* stx;
    object* stream;
    destructure_2(input->args, &stx, &stream);
    object* a = syntax_value(stx);
    fprintf(file_stream_file(stream), "%s", string_value(symbol_name(a)));
    return alloc_continuation_call(input->stack, input->cont, nothing_obj(input->def));
}

static object* print_syntax_empty(proc_input* input) {
    object* stx;
    object* stream;
    destructure_2(input->args, &stx, &stream);
    object* type = syntax_read_type(stx);
    fprintf(file_stream_file(stream), "%c%c", read_type_opening_bracket(type), read_type_closing_bracket(type));
    return alloc_continuation_call(input->stack, input->cont, nothing_obj(input->def));
}

static object* print_syntax_sequence(proc_input* input) {
    object* stx;
    object* stream;
    destructure_2(input->args, &stx, &stream);
    object* a = syntax_value(stx);
    object* type = syntax_read_type(stx);
    object* open = read_type_opening_string(type);
    object* close = read_type_closing_string(type);
    return alloc_proc_call(input->stack, print_sequence_obj(input->def), alloc_array_4(input->stack, open, close, a, stream), input->cont);
}

static object* print_sequence_element(proc_input* input) {
    object* a;
    object* stream;
    destructure_2(input->args, &a, &stream);
    sequence_split split = alloc_sequence_split(input->stack, input->def, a);
    object* cont;
    if (is_sequence_end(split.rest)) {
        cont = input->cont;
    }
    else {
        object* next_call = alloc_proc_call(input->stack, print_sequence_element_obj(input->def), alloc_array_2(input->stack, split.rest, stream), input->cont);
        object* next_cont = alloc_discarding_continuation(input->stack, next_call);
        object* space_call = alloc_proc_call(input->stack, print_string_obj(input->def), alloc_array_2(input->stack, alloc_string(input->stack, " "), stream), next_cont);
        cont = alloc_discarding_continuation(input->stack, space_call);
    }
    return alloc_proc_call(input->stack, print_obj(input->def), alloc_array_2(input->stack, split.first, stream), cont);
}

static void init_print_by_type(print_objects* result) {
    for (object_type type = 0; type < type_count; type++) {
        init_primitive_procedure(location_static, print_nothing, &result->by_type[type]);
    }
    init_primitive_procedure(location_static, print_syntax, &result->by_type[type_syntax]);
    init_primitive_procedure(location_static, print_boolean, &result->by_type[type_boolean]);
    init_primitive_procedure(location_static, print_string, &result->by_type[type_string]);
    init_primitive_procedure(location_static, print_symbol, &result->by_type[type_symbol]);
    init_primitive_procedure(location_static, print_error, &result->by_type[type_error]);
    init_primitive_procedure(location_static, print_empty, &result->by_type[type_empty]);
    init_primitive_procedure(location_static, print_value_sequence, &result->by_type[type_list]);
    init_primitive_procedure(location_static, print_value_sequence, &result->by_type[type_array_link]);
}

static void init_print_syntax_by_type(print_objects* result) {
    for (object_type type = 0; type < type_count; type++) {
        init_primitive_procedure(location_static, print_syntax_nothing, &result->syntax_by_type[type]);
    }
    init_primitive_procedure(location_static, print_syntax_boolean, &result->syntax_by_type[type_boolean]);
    init_primitive_procedure(location_static, print_syntax_string, &result->syntax_by_type[type_string]);
    init_primitive_procedure(location_static, print_syntax_symbol, &result->syntax_by_type[type_symbol]);
    init_primitive_procedure(location_static, print_syntax_empty, &result->syntax_by_type[type_empty]);
    init_primitive_procedure(location_static, print_syntax_sequence, &result->syntax_by_type[type_list]);
    init_primitive_procedure(location_static, print_syntax_sequence, &result->syntax_by_type[type_array_link]);
}

void init_print_objects(print_objects* result) {
    init_file_stream(location_static, stdout, &result->stdout);
    init_primitive_procedure(location_static, print_proc, &result->print);
    init_primitive_procedure(location_static, print_c_string, &result->string);
    init_primitive_procedure(location_static, print_nonempty_sequence, &result->sequence);
    init_primitive_procedure(location_static, print_sequence_element, &result->sequence_element);
    init_print_by_type(result);
    init_print_syntax_by_type(result);
}
