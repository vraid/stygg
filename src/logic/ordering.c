#include "ordering.h"

#include "algorithms/merge-sort.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/types.h"
#include "data/atomic.h"
#include "data/streams.h"
#include "data/strings.h"
#include "data/symbols.h"
#include "memory/handling.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"
#include "object/size.h"
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "sequence/array.h"
#include "sequence/generic.h"
#include "util/ignore.h"

#include <stdlib.h>
#include <string.h>

static int compare_char(char a, char b) {
    return (b < a) - (a < b);
}

static int compare_index_t(index_t a, index_t b) {
    return (b < a) - (a < b);
}

static int compare_type(def* def, logical_type a, logical_type b) {
    ignore_1(def);
    return (b < a) - (a < b);
}

static int compare_boolean(def* def, object* a, object* b) {
    ignore_1(def);
    return compare_char(boolean_value(a), boolean_value(b));
}

static int compare_string(def* def, object* a, object* b) {
    ignore_1(def);
    int res = strcmp(string_value(a), string_value(b));
    return res < 0 ? -1 : (res > 0);
}

static int compare_symbol(def* def, object* a, object* b) {
    return compare_string(def, symbol_name(a), symbol_name(b));
}

static int comparison_error(def* def, object* a, object* b) {
    printf("error, comparison reached for %s\n", type_name(a->type));
    ignore_2(def, b);
    return 0;
}

static int compare_sequence(def* def, object* a, object* b) {
    int lcomp = compare_index_t(sequence_length(a), sequence_length(b));
    if (lcomp != 0) {
        return lcomp;
    }
    else {
        object* objs[2] = {a, b};
        sequence_split split[2];
        unsigned long max_size = sizeof(array_link);
        memory_space space[2];
        for (int n = 0; n < 2; n++) {
            space[n] = empty_memory_space();
            init_memory_space_manual(space+n, loc_none, max_size, alloca(max_size));
            split[n] = alloc_sequence_split(space+n, def, objs[n]);
        }
        while (1) {
            int comp = compare(def, split[0].first, split[1].first);
            if (comp != 0) {
                return comp;
            }
            else if (split[0].rest == empty_obj(def)) {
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

void init_ordering_objects(ordering_objects* result) {
    for (logical_type type = 0; type < logical_type_count; type++) {
        result->comparison[type] = &comparison_error;
    }

    result->comparison[logical_type_boolean] = &compare_boolean;
    result->comparison[logical_type_string] = &compare_string;
    result->comparison[logical_type_symbol] = &compare_symbol;
    result->comparison[logical_type_sequence] = &compare_sequence;
}

int compare(def* def, object* a, object* b) {
    logical_type at = object_type_logical_type(def, a->type);
    logical_type bt = object_type_logical_type(def, b->type);
    int tcomp = compare_type(def, at, bt);
    if (tcomp != 0) {
        return tcomp;
    }
    else if (a == b) {
        return 0;
    }
    else {
        return comparison_func(def, at)(def, a, b);
    }
}
