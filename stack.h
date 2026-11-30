//
// Created by akash on 11/24/2026.
//

#ifndef STACK_H
#define STACK_H

#include "data_structures.h"

pSTACK createStack(int capacity);
void freeStack(pSTACK s);
bool stackIsEmpty(pSTACK s);
bool stackIsFull(pSTACK s);
void push(pSTACK s, pELEMENT e);
pELEMENT pop(pSTACK s);

#endif

