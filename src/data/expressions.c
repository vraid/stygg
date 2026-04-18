#include "expressions.h"

#include "core/objects.h"
#include "object/casting.h"

bracket_type expression_brackets(object* obj) {
    return to_expression(obj)->brackets;
}

syntax_type expression_syntax(object* obj) {
    return to_expression(obj)->syntax;
}

object* expression_type(object* obj) {
    return to_expression(obj)->type;
}

object* expression_value(object* obj) {
    return to_expression(obj)->value;
}
