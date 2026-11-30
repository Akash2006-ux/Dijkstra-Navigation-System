//
// Created by akash on 11/27/2026.
//


#ifndef GRAPH_H
#define GRAPH_H

#include "data_structures.h"

void printADJ(int n, pNODE *ADJ);

// This runs Dijkstra from source s. Updates V[i]->key and V[i]->pi for all i
void dijkstra(int n, pVERTEX *V, pNODE *ADJ, int s);

// This prints the shortest-path length from s to t also assumes last dijkstra from s
void printLength(int n, pVERTEX *V, int s, int t);

// This prints the shortest path from s to t also assumes last dijkstra from s
void printPath(int n, pVERTEX *V, pSTACK stack, int s, int t);

#endif