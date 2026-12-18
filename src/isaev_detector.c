#include "isaev_detector.h"
#include <stddef.h>

/** Transition: new state and Mealy output. */
typedef struct IsaevEdge {
    unsigned int next;
    int output;
} IsaevEdge;

/* The table is derived from longest proper suffix equal to a prefix of 01010. */
static const IsaevEdge isaev_prefix_edges[5][2] = {
    {{1U, 0}, {0U, 0}},
    {{1U, 0}, {2U, 0}},
    {{3U, 0}, {0U, 0}},
    {{1U, 0}, {4U, 0}},
    {{3U, 1}, {0U, 0}}
};

/* Residue after consuming the bit: bit 0 retains it, bit 1 increments modulo 6. */
static const unsigned int isaev_residue_edges[6][2] = {
    {0U, 1U}, {1U, 2U}, {2U, 3U},
    {3U, 4U}, {4U, 5U}, {5U, 0U}
};

void isaev_prefix_reset(IsaevPrefixMachine *machine)
{
    if (machine != NULL) {
        machine->prefix_depth = 0U;
    }
}

int isaev_prefix_lookup(unsigned int state, unsigned int bit, unsigned int *next, int *out)
{
    if ((state >= 5U) || (bit > 1U) || (next == NULL) || (out == NULL)) {
        return -1;
    }
    *next = isaev_prefix_edges[state][bit].next;
    *out = isaev_prefix_edges[state][bit].output;
    return 0;
}

int isaev_prefix_feed(IsaevPrefixMachine *machine, unsigned int bit)
{
    unsigned int destination;
    int signal;
    if (machine == NULL) {
        return -1;
    }
    if (isaev_prefix_lookup(machine->prefix_depth, bit, &destination, &signal) != 0) {
        return -1;
    }
    machine->prefix_depth = destination;
    return signal;
}

void isaev_ones_reset(IsaevOnesMachine *machine)
{
    if (machine != NULL) {
        machine->residue = 0U;
    }
}

int isaev_ones_feed(IsaevOnesMachine *machine, unsigned int bit)
{
    if ((machine == NULL) || (machine->residue >= 6U) || (bit > 1U)) {
        return -1;
    }
    machine->residue = isaev_residue_edges[machine->residue][bit];
    return (machine->residue == 0U) ? 1 : 0;
}
