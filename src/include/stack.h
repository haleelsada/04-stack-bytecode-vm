#ifndef STACK_H
#define STACK_H

#include <stdint.h>
#include <stdbool.h>

#define STACK_MAX 1024

typedef struct {
    int32_t data[STACK_MAX];
    int top;   // points to next free slot
} Stack;

void stack_init(Stack *s);
bool stack_push(Stack *s, int32_t value);
bool stack_pop(Stack *s, int32_t *out);
bool stack_peek(Stack *s, int32_t *out);
bool stack_is_empty(Stack *s);

#endif
