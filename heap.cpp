//
// Created by akash on 11/27/2026.
//


#include "heap.h"
#include <cstdlib>

pHEAP createHeap(int capacity) {
    pHEAP h = (pHEAP)calloc(1, sizeof(HEAP));
    h->capacity = capacity;
    h->size = 0;
    h->H = (pELEMENT *)calloc(capacity + 1, sizeof(pELEMENT));
    return h;
}

void freeHeap(pHEAP h) {
    if (!h) return;
    free(h->H);
    free(h);
}

bool heapIsEmpty(pHEAP h) { return h->size == 0; }
bool heapIsFull(pHEAP h) { return h->size == h->capacity; }

static void swapPos(pHEAP h, int i, int j) {
    pELEMENT tmp = h->H[i];
    h->H[i] = h->H[j];
    h->H[j] = tmp;
    h->H[i]->position = i;
    h->H[j]->position = j;
}

static void bubbleUp(pHEAP h, int pos) {
    while (pos > 1) {
        int parent = pos / 2;
        if (h->H[parent]->key <= h->H[pos]->key) break;
        swapPos(h, parent, pos);
        pos = parent;
    }
}

static void bubbleDown(pHEAP h, int pos) {
    while (true) {
        int left = 2 * pos;
        int right = 2 * pos + 1;
        int smallest = pos;
        if (left <= h->size && h->H[left]->key < h->H[smallest]->key)
            smallest = left;
        if (right <= h->size && h->H[right]->key < h->H[smallest]->key)
            smallest = right;
        if (smallest == pos) break;
        swapPos(h, pos, smallest);
        pos = smallest;
    }
}

void insertHeap(pHEAP h, pELEMENT e) {
    if (heapIsFull(h)) return;
    h->size++;
    h->H[h->size] = e;
    e->position = h->size;
    bubbleUp(h, h->size);
}

pELEMENT extractMin(pHEAP h) {
    if (heapIsEmpty(h)) return nullptr;
    pELEMENT min = h->H[1];
    h->H[1] = h->H[h->size];
    h->H[1]->position = 1;
    h->size--;
    if (h->size > 0) bubbleDown(h, 1);
    min->position = 0;
    return min;
}

void decreaseKey(pHEAP h, int pos, double newKey) {
    if (pos < 1 || pos > h->size) return;
    if (newKey >= h->H[pos]->key) return;
    h->H[pos]->key = newKey;
    bubbleUp(h, pos);
}

void buildHeap(pHEAP h) {
    for (int i = h->size / 2; i >= 1; i--)
        bubbleDown(h, i);
}