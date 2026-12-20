#include "ordering.h"

#include "algorithms/merge-sort.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/type-names.h"
#include "core/types.h"
#include "data/atomic.h"
#include "data/streams.h"
#include "data/strings.h"
#include "data/symbols.h"
#include "memory/handling.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "object/size.h"
#include "collection/destructure.h"
#include "collection/array.h"
#include "collection/list.h"
#include "util/ignore.h"

#include <stdlib.h>
#include <string.h>

#define compare_macro(a, b) (b < a) - (a < b)

static int compare_char(char a, char b) {
    return (b < a) - (a < b);
}

static int compare_index_t(index_t a, index_t b) {
    return (b < a) - (a < b);
}

static int compare_char_strings(char* a, char* b) {
    int res = strcmp(a, b);
    return res < 0 ? -1 : (res > 0);
}

static int compare_boolean(defs* def, object* a, object* b) {
    ignore_1(def);
    return compare_char(boolean_value(a), boolean_value(b));
}

static int compare_string(defs* def, object* a, object* b) {
    ignore_1(def);
    return compare_char_strings(string_value(a), string_value(b));
}

static int compare_symbol(defs* def, object* a, object* b) {
    ignore_1(def);
    return compare_char_strings(symbol_value(a), symbol_value(b));
}

static int compare_index(defs* def, object* a, object* b) {
    ignore_1(def);
    return compare_index_t(index_value(a), index_value(b));
}

static int comparison_error(defs* def, object* a, object* b) {
    ignore_2(def, b);
    printf("error, comparison reached for %s\n", type_name(a->type));
    return 0;
}

static int compare_sequence(defs* def, object* a, object* b) {
    index_t alength = sequence_length(a);
    int lcomp = compare_index_t(alength, sequence_length(b));
    if (lcomp != 0) {
        return lcomp;
    }
    else if (alength == 0) {
        return 0;
    }
    else {
        object* objs[2] = {a, b};
        sequence_split split[2];
        unsigned long max_size = sizeof(array_link);
        memory_space space[2];
        for (int n = 0; n < 2; n++) {
            space[n] = empty_memory_space();
            init_memory_space(space+n, loc_none, max_size, alloca(max_size));
            split[n] = alloc_sequence_split(space+n, def, objs[n]);
        }
        while (1) {
            int comp = compare(def, split[0].first, split[1].first);
            if (comp != 0) {
                return comp;
            }
            else if (is_sequence_end(split[0].rest)) {
                return 0;
            }
            for (int n = 0; n < 2; n++) {
                space[n].used = 0;
                split[n] = alloc_sequence_split(space+n, def, split[n].rest);
            }
        }
        return 0;
    }
}

static int compare_hash_table(defs* def, object* a, object* b) {
    int countcomp = compare_index_t(to_hash_table(a)->element_count, to_hash_table(b)->element_count);
    if (countcomp != 0) {
        return countcomp;
    }
    return compare_sequence(def, to_hash_table(a)->arrays, to_hash_table(b)->arrays);
}

static int compare_set(defs* def, object* a, object* b) {
    return compare(def, to_set(a)->table, to_set(b)->table);
}

static int compare_assoc(defs* def, object* a, object* b) {
    return compare(def, to_assoc(a)->table, to_assoc(b)->table);
}

static int compare_expression(defs* def, object* a, object* b) {
    expression* aexpr = to_expression(a);
    expression* bexpr = to_expression(b);
    int tcomp = compare_index_t(aexpr->syntax, bexpr->syntax);
    if (tcomp != 0) {
        return tcomp;
    }
    return compare(def, aexpr->value, bexpr->value);
}

void init_ordering_objects(ordering_objects* result) {
    for (logical_type type = 0; type < logical_type_count; type++) {
        result->comparison[type] = &comparison_error;
    }

    result->comparison[logical_type_boolean] = &compare_boolean;
    result->comparison[logical_type_string] = &compare_string;
    result->comparison[logical_type_symbol] = &compare_symbol;
    result->comparison[logical_type_index] = &compare_index;
    result->comparison[logical_type_array] = &compare_sequence;
    result->comparison[logical_type_list] = &compare_sequence;
    result->comparison[logical_type_hash_table] = &compare_hash_table;
    result->comparison[logical_type_set] = &compare_set;
    result->comparison[logical_type_assoc] = &compare_assoc;
    result->comparison[logical_type_type] = &compare_expression;
}

int compare(defs* def, object* a, object* b) {
    if (a == b) {
        return 0;
    }
    logical_type at = object_type_logical_type(def, a->type);
    logical_type bt = object_type_logical_type(def, b->type);
    int tcomp = compare_macro(at, bt);
    if (tcomp != 0) {
        return tcomp;
    }
    else {
        return comparison_func(def, at)(def, a, b);
    }
}
