#ifndef GUARD_TYPESYSTEM_INFERENCE
#define GUARD_TYPESYSTEM_INFERENCE

#include "core/transforms.h"

typedef struct inference_objects {
    primitive_proc infer;
    primitive_proc principal;
    primitive_proc close;
    primitive_proc infer_return_expression;
    primitive_proc infer_return_type;
    primitive_proc with_substitution;
    primitive_proc merge_substitutions;
    primitive_proc map;
    primitive_proc map_element;
    primitive_proc uniform;
    primitive_proc unify_reduce;
} inference_objects;

void init_type_inference_objects(inference_objects* result);
void init_inference_transforms(syntax_transform* transforms);

#endif
