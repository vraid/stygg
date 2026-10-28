#include "brackets.h"

#include "core/types.h"

static char bracket_opening_chars[bracket_count] = {'\0', '(', '[', '{'};
static char bracket_closing_chars[bracket_count] = {'\0', ')', ']', '}'};

char bracket_opening_char(bracket_type type) { return bracket_opening_chars[type]; }
char bracket_closing_char(bracket_type type) { return bracket_closing_chars[type]; }
