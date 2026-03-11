#include "./include/callstack.h"

void callstack_init(CallStack *cs) {
    cs->top = 0;
}

bool callstack_push(CallStack *cs, int value) {
    if (cs->top >= CALLSTACK_MAX)
        return false;
    cs->data[cs->top++] = value;
    return true;
}

bool callstack_pop(CallStack *cs, int *out) {
    if (cs->top <= 0)
        return false;
    *out = cs->data[--cs->top];
    return true;
}

bool callstack_is_empty(CallStack *cs) {
    return cs->top == 0;
}
