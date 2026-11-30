//
// Created by akash on 11/27/2026.
//

#include "main.h"
#include "util.h"
#include "graph.h"
#include "heap.h"
#include "stack.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <iostream>

bool isValidPrint(const LastComputation &state, int s, int t) {
    if (!state.valid) return false;
    if (s != state.source) return false;
    if (state.isSinglePair && t != state.destination) return false;
    return true;
}

int main(int argc, char *argv[]) {
    if (!validateArgs(argc, argv)) {
        fprintf(stderr, "Usage: ./PJ5 <InputFile> <GraphType> <Flag>\n");
        return 1;
    }

    std::string typeStr = argv[2];
    bool directed = (typeStr == "DirectedGraph");
    int flag = atoi(argv[3]);

    int n = 0, m = 0;
    pVERTEX *V = nullptr;
    pNODE *ADJ = nullptr;

    if (!readGraph(argv[1], directed, flag, n, m, V, ADJ)) {
        return 1;
    }

    pHEAP heap = createHeap(n);
    pSTACK stack = createStack(n);
    (void)heap; // This is the heap created per Dijkstra run and kept for spec compliance

    LastComputation state;
    state.valid = false;
    state.isSinglePair = false;
    state.source = -1;
    state.destination = -1;

    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "Stop") {
            break;
        } else if (cmd == "PrintADJ") {
            printADJ(n, ADJ);
        } else if (cmd == "SinglePair") {
            int s, t;
            std::cin >> s >> t;
            dijkstra(n, V, ADJ, s);
            state.valid = true;
            state.isSinglePair = true;
            state.source = s;
            state.destination = t;
        } else if (cmd == "SingleSource") {
            int s;
            std::cin >> s;
            dijkstra(n, V, ADJ, s);
            state.valid = true;
            state.isSinglePair = false;
            state.source = s;
            state.destination = -1;
        } else if (cmd == "PrintLength") {
            int s, t;
            std::cin >> s >> t;
            if (!isValidPrint(state, s, t)) {
                fprintf(stderr, "Error: Invalid instruction.\n");
                continue;
            }
            printLength(n, V, s, t);
        } else if (cmd == "PrintPath") {
            int s, t;
            std::cin >> s >> t;
            if (!isValidPrint(state, s, t)) {
                fprintf(stderr, "Error: Invalid instruction.\n");
                continue;
            }
            printPath(n, V, stack, s, t);
        } else {
            fprintf(stderr, "Error: Invalid instruction.\n");
        }
    }

    freeStack(stack);
    freeHeap(heap);
    freeGraph(n, V, ADJ);
    return 0;
}