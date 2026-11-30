//
// Created by akash on 11/27/2026.
//


#ifndef HEAP_H
#define HEAP_H

#include "data_structures.h"

pHEAP createHeap(int capacity);
void freeHeap(pHEAP h);
bool heapIsEmpty(pHEAP h);
bool heapIsFull(pHEAP h);
void insertHeap(pHEAP h, pELEMENT e);
pELEMENT extractMin(pHEAP h);
void decreaseKey(pHEAP h, int pos, double newKey);
void buildHeap(pHEAP h);

#endif