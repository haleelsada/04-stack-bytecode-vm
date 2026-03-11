#include "./include/stack.h"

void stack_init(Stack *s) {
    s->top = 0;
}

bool stack_push(Stack *s, int32_t value) {
    if (s->top >= STACK_MAX)
        return false; // overflow
    s->data[s->top++] = value;
    return true;
}

bool stack_pop(Stack *s, int32_t *out) {
    if (s->top <= 0)
        return false; // underflow
    *out = s->data[--s->top];
    return true;
}

bool stack_peek(Stack *s, int32_t *out) {
    if (s->top <= 0)
        return false;
    *out = s->data[s->top - 1];
    return true;
}

bool stack_is_empty(Stack *s) {
    return s->top == 0;
}
