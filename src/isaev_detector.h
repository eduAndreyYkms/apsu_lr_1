/** @file isaev_detector.h
 *  Bit-pattern Mealy detector and modulo-six counter (ISO C90).
 */
#ifndef ISAEV_DETECTOR_H
#define ISAEV_DETECTOR_H

/** Prefix length already matched in 01010; values 0 through 4. */
typedef struct IsaevPrefixMachine {
    unsigned int prefix_depth;
} IsaevPrefixMachine;

/** Number of ones modulo six. */
typedef struct IsaevOnesMachine {
    unsigned int residue;
} IsaevOnesMachine;

/** Reset the detector to its initial prefix. */
void isaev_prefix_reset(IsaevPrefixMachine *machine);
/** Consume one bit; returns 1 exactly when 01010 ends at this bit. */
int isaev_prefix_feed(IsaevPrefixMachine *machine, unsigned int bit);
/** Reset the counter to residue zero. */
void isaev_ones_reset(IsaevOnesMachine *machine);
/** Consume a bit; returns 1 if the new number of ones is divisible by 6. */
int isaev_ones_feed(IsaevOnesMachine *machine, unsigned int bit);
/** Return a transition for one prefix state and symbol (0 on success). */
int isaev_prefix_lookup(unsigned int state, unsigned int bit, unsigned int *next, int *out);

#endif
