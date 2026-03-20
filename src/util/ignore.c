#include "ignore.h"

void ignore_1(void* a) {
    a = a;
}

void ignore_2(void* a, void* b) {
    a = a;
    b = b;
}

void ignore_3(void* a, void* b, void* c) {
    a = a;
    b = b;
    c = c;
}
