#include "definitions.h"
#include "objects.h"

static char* type_names[type_count] = {
    "void",
    "syntax",
    "read-type",
    "read-entry",
    "read-table",
    "boolean",
    "string",
    "symbol",
    "empty",
    "list",
    "array-internal",
    "array-link",
    "array-element",
    "binding",
    "environment",
    "primitive-procedure",
    "primitive-function",
    "primitive-syntax",
    "proc-call",
    "continuation",
    "continuation-call",
    "error",
    "function",
    "file-stream",
    "string-stream",
    "terminate"};

char* type_name(object_type type) { return type_names[type]; }

object* nothing_obj(definitions* def) { return &def->nothing; }

object* false_obj(definitions* def) { return (object*)&def->boolean.false; }
object* true_obj(definitions* def) { return (object*)&def->boolean.true; }
object* boolean_obj(definitions* def, char value) { return value ? true_obj(def) : false_obj(def); }
object* is_false_obj(definitions* def) { return (object*)&def->boolean.is_true.function; }
object* is_true_obj(definitions* def) { return (object*)&def->boolean.is_false.function; }
object* syntax_and_obj(definitions* def) { return (object*)&def->boolean.and_syntax.syntax; }
object* and_element_obj(definitions* def) { return (object*)&def->boolean.and_element; }
object* syntax_or_obj(definitions* def) { return (object*)&def->boolean.or_syntax.syntax; }
object* or_element_obj(definitions* def) { return (object*)&def->boolean.or_element; }

object* if_return_obj(definitions* def) { return (object*)&def->conditional.if_return; }
object* syntax_if_obj(definitions* def) { return (object*)&def->conditional.if_syntax.syntax; }

object* empty_obj(definitions* def) { return &def->sequence.empty; }
object* is_empty_obj(definitions* def) { return (object*)&def->sequence.is_empty.function; }
object* link_obj(definitions* def) { return (object*)&def->sequence.link.function; }
object* reverse_to_array_obj(definitions* def) { return (object*)&def->sequence.reverse_to_array; }

object* util_identity_obj(definitions* def) { return (object*)&def->util.identity; }

object* is_equivalent_obj(definitions* def) { return (object*)&def->equivalence.is_equivalent.function; }
object* equivalence_obj(definitions* def) { return (object*)&def->equivalence.equivalence; }
object* equivalence_by_type_obj(definitions* def, object_type type) { return (object*)&def->equivalence.by_type[type]; }
object* array_element_equivalence_obj(definitions* def) { return (object*)&def->equivalence.array_element; }

object* eval_obj(definitions* def) { return (object*)&def->eval.eval; }
object* eval_any_obj(definitions* def) { return (object*)&def->eval.eval_any; }
object* reject_syntax_obj(definitions* def) { return (object*)&def->eval.reject_syntax; }
object* eval_syntax_atom_obj(definitions* def) { return (object*)&def->eval.syntax_atom; }
object* eval_syntax_list_obj(definitions* def) { return (object*)&def->eval.syntax_list; }
object* eval_syntax_list_initial_dispatch_obj(definitions* def) { return (object*)&def->eval.syntax_list_initial_dispatch; }
object* eval_sequence_obj(definitions* def) { return (object*)&def->eval.sequence; }
object* eval_sequence_element_obj(definitions* def) { return (object*)&def->eval.sequence_element; }
object* eval_by_type_obj(definitions* def, object_type type) { return (object*)&def->eval.by_type[type]; }
object* eval_syntax_by_type_obj(definitions* def, object_type type) { return (object*)&def->eval.syntax_by_type[type]; }
object* eval_syntax_list_initial_by_type(definitions* def, object_type type) { return (object*)&def->eval.syntax_list_initial_by_type[type]; }

object* stdout_obj(definitions* def) { return (object*)&def->print.stdout; }
object* print_obj(definitions* def) { return (object*)&def->print.print; }
object* print_string_obj(definitions* def) { return (object*)&def->print.string; }
object* print_by_type_obj(definitions* def, object_type type) { return (object*)&def->print.by_type[type]; }
object* print_syntax_by_type_obj(definitions* def, object_type type) { return (object*)&def->print.syntax_by_type[type]; }
object* print_sequence_obj(definitions* def) { return (object*)&def->print.sequence; }
object* print_sequence_element_obj(definitions* def) { return (object*)&def->print.sequence_element; }

object* stdin_obj(definitions* def) { return (object*)&def->read.stdin; }
object* read_atomic_type_obj(definitions* def) { return (object*)&def->read.atomic_type; }
object* read_obj(definitions* def) { return (object*)&def->read.read; }
object* read_value_obj(definitions* def) { return (object*)&def->read.value; }
object* read_string_obj(definitions* def) { return (object*)&def->read.string; }
object* read_nonstring_obj(definitions* def) { return (object*)&def->read.nonstring; }
object* read_number_obj(definitions* def) { return (object*)&def->read.number; }
object* read_list_obj(definitions* def) { return (object*)&def->read.list; }
object* read_list_start_obj(definitions* def) { return (object*)&def->read.list_start; }
object* read_hashed_obj(definitions* def) { return (object*)&def->read.hashed; }
object* read_atom_type_obj(definitions* def) { return (object*)&def->read.atom_type; }
object* read_list_type_obj(definitions* def) { return (object*)&def->read.list_type; }
object* make_syntax_obj(definitions* def) { return (object*)&def->read.make_syntax; }
object* assert_is_list_obj(definitions* def) { return (object*)&def->read.assert_is_list; }
object* read_false_obj(definitions* def) { return (object*)&def->read.read_false; }
object* read_true_obj(definitions* def) { return (object*)&def->read.read_true; }

object* repl_loop_obj(definitions* def) { return (object*)&def->repl.loop; }
object* repl_read_obj(definitions* def) { return (object*)&def->repl.read; }
object* repl_eval_obj(definitions* def) { return (object*)&def->repl.eval; }
object* repl_print_obj(definitions* def) { return (object*)&def->repl.print; }
object* terminate_obj(definitions* def) { return (object*)&def->repl.terminate; }
