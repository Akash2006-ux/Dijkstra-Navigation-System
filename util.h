//
// Created by akash on 11/24/2026.
//

#ifndef UTIL_H
#define UTIL_H

#include "data_structures.h"

// This validates command-line arguments. Returns 1 if valid, 0 otherwise
int validateArgs(int argc, char *argv[]);

// Reads the graph from filename into V and ADJ arrays
// Returns 1 on success, 0 on failure.
int readGraph(const char *filename, bool directed, int flag,
              int &n, int &m, pVERTEX *&V, pNODE *&ADJ);

// This frees the V array and ADJ lists
void freeGraph(int n, pVERTEX *V, pNODE *ADJ);

#endif