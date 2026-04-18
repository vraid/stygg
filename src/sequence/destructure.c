#include "destructure.h"

#include "core/objects.h"
#include "core/structs.h"
#include "object/casting.h"
#include "sequence/array.h"
#include "sequence/generic.h"

void destructure_1(object* obj, object** a) {
    switch (obj->type) {
        case type_list: {
            (*a) = to_list(obj)->first;
            break;
        }
        case type_array_link: {
            index_t length = 1;
            object* target[length];
            copy_from_array(target, obj, length);
            (*a) = target[0];
            break;
        }
        default: {

        }
    }
}

void destructure_2(object* obj, object** a, object** b) {
    switch (obj->type) {
        case type_list: {
            list_type* ls = to_list(obj);
            (*a) = ls->first;
            destructure_1(ls->rest, b);
            break;
        }
        case type_array_link: {
            index_t length = 2;
            object* target[length];
            copy_from_array(target, obj, length);
            (*a) = target[0];
            (*b) = target[1];
            break;
        }
        default: {

        }
    }
}

void destructure_3(object* obj, object** a, object** b, object** c) {
    switch (obj->type) {
        case type_list: {
            list_type* ls = to_list(obj);
            (*a) = ls->first;
            destructure_2(ls->rest, b, c);
            break;
        }
        case type_array_link: {
            index_t length = 3;
            object* target[length];
            copy_from_array(target, obj, length);
            (*a) = target[0];
            (*b) = target[1];
            (*c) = target[2];
            break;
        }
        default: {

        }
    }
}

void destructure_4(object* obj, object** a, object** b, object** c, object** d) {
    switch (obj->type) {
        case type_list: {
            list_type* ls = to_list(obj);
            (*a) = ls->first;
            destructure_3(ls->rest, b, c, d);
            break;
        }
        case type_array_link: {
            index_t length = 4;
            object* target[length];
            copy_from_array(target, obj, length);
            (*a) = target[0];
            (*b) = target[1];
            (*c) = target[2];
            (*d) = target[3];
            break;
        }
        default: {
            
        }
    }
}
