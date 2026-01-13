#ifndef GUARD_CORE_SYNTAX
#define GUARD_CORE_SYNTAX

typedef enum {
	syntax_quote,
    syntax_call_proc,
	syntax_let,
	syntax_lambda,
	syntax_if,
	syntax_and,
	syntax_or,
	syntax_list,
	syntax_count} syntax_procedure_type;

#endif
