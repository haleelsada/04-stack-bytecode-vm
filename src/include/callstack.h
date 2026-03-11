#ifndef CALLSTACK_H
#define CALLSTACK_H

#include <stdbool.h>

#define CALLSTACK_MAX 256

typedef struct {
    int data[CALLSTACK_MAX];
    int top;
} CallStack;

void callstack_init(CallStack *cs);
bool callstack_push(CallStack *cs, int value);
bool callstack_pop(CallStack *cs, int *out);
bool callstack_is_empty(CallStack *cs);

#endif
