//
// Created by akash on 11/27/2026.
//

#include "graph.h"
#include "heap.h"
#include "stack.h"
#include <cstdio>
#include <cstdlib>

void printADJ(int n, pNODE *ADJ) {
    for (int i = 1; i <= n; i++) {
        printf("ADJ[%d]:", i);
        pNODE cur = ADJ[i];
        while (cur) {
            printf("-->[%d %d: %4.2lf]", cur->u, cur->v, cur->w);
            cur = cur->next;
        }
        printf("\n");
    }
}

void dijkstra(int n, pVERTEX *V, pNODE *ADJ, int s) {
    // This is to reset
    for (int i = 1; i <= n; i++) {
        V[i]->color = WHITE;
        V[i]->key = DBL_MAX;
        V[i]->pi = -1;
        V[i]->position = 0;
    }

    pHEAP heap = createHeap(n);

    V[s]->key = 0.0;
    V[s]->color = GRAY;
    insertHeap(heap, V[s]);

    while (!heapIsEmpty(heap)) {
        pELEMENT u = extractMin(heap);
        u->color = BLACK;

        pNODE cur = ADJ[u->index];
        while (cur) {
            pVERTEX v = V[cur->v];
            if (v->color != BLACK) {
                double nd = u->key + cur->w;
                if (nd < v->key) {
                    v->key = nd;
                    v->pi = u->index;
                    if (v->color == WHITE) {
                        v->color = GRAY;
                        insertHeap(heap, v);
                    } else {
                        decreaseKey(heap, v->position, nd);
                    }
                }
            }
            cur = cur->next;
        }
    }

    freeHeap(heap);
}

void printLength(int n, pVERTEX *V, int s, int t) {
    (void)n;
    if (V[t]->key == DBL_MAX) {
        printf("There is no path from %d to %d.\n", s, t);
    } else {
        printf("The length of the shortest path from %d to %d is: %8.2lf\n",
               s, t, V[t]->key);
    }
}

void printPath(int n, pVERTEX *V, pSTACK stack, int s, int t) {
    (void)n;
    if (V[t]->key == DBL_MAX) {
        printf("There is no path from %d to %d.\n", s, t);
        return;
    }

    int cur = t;
    while (cur != -1) {
        push(stack, V[cur]);
        if (cur == s) break;
        cur = V[cur]->pi;
    }

    printf("The shortest path from %d to %d is:\n", s, t);
    bool first = true;
    while (!stackIsEmpty(stack)) {
        pELEMENT e = pop(stack);
        if (!first) printf("-->");
        printf("[%d:%8.2lf]", e->index, e->key);
        first = false;
    }
    printf(".\n");
}