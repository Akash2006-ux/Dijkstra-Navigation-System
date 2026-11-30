//
// Created by akash on 11/24/2026.
//

#include "stack.h"
#include <cstdlib>

pSTACK createStack(int capacity) {
    pSTACK s = (pSTACK)calloc(1, sizeof(STACK));
    s->capacity = capacity;
    s->top = 0;
    s->S = (pELEMENT *)calloc(capacity + 1, sizeof(pELEMENT));
    return s;
}

void freeStack(pSTACK s) {
    if (!s) return;
    free(s->S);
    free(s);
}

bool stackIsEmpty(pSTACK s) { return s->top == 0; }
bool stackIsFull(pSTACK s) { return s->top == s->capacity; }

void push(pSTACK s, pELEMENT e) {
    if (stackIsFull(s)) return;
    s->S[++s->top] = e;
}

pELEMENT pop(pSTACK s) {
    if (stackIsEmpty(s)) return nullptr;
    return s->S[s->top--];
}