//
// Created by akash on 11/24/2026.
//

#include "util.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

int validateArgs(int argc, char *argv[]) {
    if (argc != 4) return 0;
    std::string type = argv[2];
    if (type != "DirectedGraph" && type != "UndirectedGraph") return 0;
    if (strcmp(argv[3], "0") != 0 && strcmp(argv[3], "1") != 0) return 0;
    return 1;
}

static void insertEdge(pNODE *&ADJ, int u, int idx, int from, int to,
                       double w, int flag) {
    pNODE node = (pNODE)calloc(1, sizeof(NODE));
    node->index = idx;
    node->u = from;
    node->v = to;
    node->w = w;
    node->next = nullptr;

    if (flag == 1) {
        // insert at rear
        if (ADJ[u] == nullptr) {
            ADJ[u] = node;
        } else {
            pNODE cur = ADJ[u];
            while (cur->next != nullptr) cur = cur->next;
            cur->next = node;
        }
    } else {
        // this is to insert at front
        node->next = ADJ[u];
        ADJ[u] = node;
    }
}

int readGraph(const char *filename, bool directed, int flag,
              int &n, int &m, pVERTEX *&V, pNODE *&ADJ) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, "Error: cannot open file %s\n", filename);
        return 0;
    }

    if (fscanf(fp, "%d %d", &n, &m) != 2) {
        fprintf(stderr, "Error: bad input file header\n");
        fclose(fp);
        return 0;
    }

    V = (pVERTEX *)calloc(n + 1, sizeof(pVERTEX));
    ADJ = (pNODE *)calloc(n + 1, sizeof(pNODE));

    for (int i = 1; i <= n; i++) {
        V[i] = (pVERTEX)calloc(1, sizeof(VERTEX));
        V[i]->index = i;
        V[i]->color = WHITE;
        V[i]->key = DBL_MAX;
        V[i]->pi = -1;
        V[i]->position = 0;
    }

    for (int i = 0; i < m; i++) {
        int idx, u, v;
        double w;
        if (fscanf(fp, "%d %d %d %lf", &idx, &u, &v, &w) != 4) {
            fprintf(stderr, "Error: bad edge line\n");
            fclose(fp);
            return 0;
        }
        insertEdge(ADJ, u, idx, u, v, w, flag);
        if (!directed) {
            insertEdge(ADJ, v, idx, v, u, w, flag);
        }
    }

    fclose(fp);
    return 1;
}

void freeGraph(int n, pVERTEX *V, pNODE *ADJ) {
    if (!V || !ADJ) return;
    for (int i = 1; i <= n; i++) {
        pNODE cur = ADJ[i];
        while (cur) {
            pNODE nxt = cur->next;
            free(cur);
            cur = nxt;
        }
        free(V[i]);
    }
    free(V);
    free(ADJ);
}