#ifndef GUARD_COLLECTION_DESTRUCTURE
#define GUARD_COLLECTION_DESTRUCTURE

#include "core/objects.h"

void destructure_1(object* obj, object** a);
void destructure_2(object* obj, object** a, object** b);
void destructure_3(object* obj, object** a, object** b, object** c);
void destructure_4(object* obj, object** a, object** b, object** c, object** d);
void destructure_5(object* obj, object** a, object** b, object** c, object** d, object** e);

#define capture_1(args, a) \
			object* a;\
			destructure_1(args, &a);
#define capture_2(args, a, b) \
			object* a;\
            object* b;\
			destructure_2(args, &a, &b);
#define capture_3(args, a, b, c) \
			object* a;\
            object* b;\
            object* c;\
			destructure_3(args, &a, &b, &c);
#define capture_4(args, a, b, c, d) \
			object* a;\
            object* b;\
            object* c;\
            object* d;\
			destructure_4(args, &a, &b, &c, &d);
#define capture_5(args, a, b, c, d, e) \
			object* a;\
            object* b;\
            object* c;\
            object* d;\
			object* e;\
			destructure_5(args, &a, &b, &c, &d, &e);

#endif
