//
// Created by akash on 11/27/2026.
//


#ifndef MAIN_H
#define MAIN_H

#include "data_structures.h"

// This tracks the most recent path-computation instruction
struct LastComputation {
    bool valid;        // This has a computation been performed
    bool isSinglePair; // This is true if SinglePair, false if SingleSource
    int source;
    int destination;   // This is to show only meaningful for SinglePair
};

// This returns true if the Print{Length,Path} instruction is valid under state
bool isValidPrint(const LastComputation &state, int s, int t);

#endif