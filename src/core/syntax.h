#ifndef GUARD_CORE_SYNTAX
#define GUARD_CORE_SYNTAX

typedef enum {
	syntax_none,
	syntax_literal,
	syntax_symbol,
    syntax_apply,
	syntax_let,
	syntax_lambda,
	syntax_if,
	syntax_and,
	syntax_or,
	syntax_array,
	syntax_list,
	syntax_count} syntax_type;

typedef enum {
    phase_none,
    phase_tag,
    phase_validate,
    phase_typecheck,
    phase_eval,
    phase_count} phase_type;

#endif
