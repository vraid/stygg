#ifndef GUARD_CORE_TYPES
#define GUARD_CORE_TYPES

typedef enum {
    typesystem_primitive_none,
    typesystem_primitive_boolean,
    typesystem_primitive_string,
    typesystem_primitive_symbol,
    typesystem_primitive_type_count
} typesystem_primitive_type;

typedef enum {
    typesystem_none,
    typesystem_invalid,
    typesystem_primitive,
    typesystem_expression,
    typesystem_or,
    typesystem_type_count} typesystem_type;

#endif
