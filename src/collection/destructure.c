#include "destructure.h"

#include "collection/array.h"
#include "collection/list.h"
#include "core/objects.h"
#include "core/structs.h"
#include "object/casting.h"

static void check_length(index_t expected, index_t found) {
    if (expected != found) {
        printf("array length error, expected %lu, got %lu\n", expected, found);
    }
}

void destructure_1(object* obj, object** a) {
    switch (obj->type) {
        case type_list: {
            (*a) = to_list(obj)->first;
            break;
        }
        case type_array: {
            index_t length = 1;
            check_length(length, array_length(obj));
            object* target[length];
            copy_from_array(target, obj, length, 0);
            (*a) = target[0];
            break;
        }
        case type_array_link: {
            index_t length = 1;
            object* target[length];
            check_length(length, sequence_length(obj));
            array_link* link = to_array_link(obj);
            copy_from_array(target, link->array, length, link->start);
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
        case type_array: {
            index_t length = 2;
            object* target[length];
            check_length(length, array_length(obj));
            copy_from_array(target, obj, length, 0);
            (*a) = target[0];
            (*b) = target[1];
            break;
        }
        case type_array_link: {
            index_t length = 2;
            object* target[length];
            check_length(length, sequence_length(obj));
            array_link* link = to_array_link(obj);
            copy_from_array(target, link->array, length, link->start);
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
        case type_array: {
            index_t length = 3;
            object* target[length];
            check_length(length, array_length(obj));
            copy_from_array(target, obj, length, 0);
            (*a) = target[0];
            (*b) = target[1];
            (*c) = target[2];
            break;
        }
        case type_array_link: {
            index_t length = 3;
            object* target[length];
            check_length(length, sequence_length(obj));
            array_link* link = to_array_link(obj);
            copy_from_array(target, link->array, length, link->start);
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
        case type_array: {
            index_t length = 4;
            object* target[length];
            check_length(length, array_length(obj));
            copy_from_array(target, obj, length, 0);
            (*a) = target[0];
            (*b) = target[1];
            (*c) = target[2];
            (*d) = target[3];
            break;
        }
        case type_array_link: {
            index_t length = 4;
            object* target[length];
            check_length(length, sequence_length(obj));
            array_link* link = to_array_link(obj);
            copy_from_array(target, link->array, length, link->start);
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

void destructure_5(object* obj, object** a, object** b, object** c, object** d, object** e) {
    switch (obj->type) {
        case type_list: {
            list_type* ls = to_list(obj);
            (*a) = ls->first;
            destructure_4(ls->rest, b, c, d, e);
            break;
        }
        case type_array: {
            index_t length = 5;
            object* target[length];
            check_length(length, array_length(obj));
            copy_from_array(target, obj, length, 0);
            (*a) = target[0];
            (*b) = target[1];
            (*c) = target[2];
            (*d) = target[3];
            (*e) = target[4];
            break;
        }
        case type_array_link: {
            index_t length = 5;
            object* target[length];
            check_length(length, sequence_length(obj));
            array_link* link = to_array_link(obj);
            copy_from_array(target, link->array, length, link->start);
            (*a) = target[0];
            (*b) = target[1];
            (*c) = target[2];
            (*d) = target[3];
            (*e) = target[4];
            break;
        }
        default: {
            
        }
    }
}
