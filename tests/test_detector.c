#include "isaev_detector.h"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

static void test_word(const char *bits, const char *expected)
{
    IsaevPrefixMachine machine;
    size_t index;
    isaev_prefix_reset(&machine);
    assert(strlen(bits) == strlen(expected));
    for (index = 0U; bits[index] != '\0'; ++index) {
        int result = isaev_prefix_feed(&machine, (unsigned int)(bits[index] - '0'));
        assert(result == (int)(expected[index] - '0'));
    }
}

static void test_edge_coverage(void)
{
    unsigned int visited[5][2] = {{0U, 0U}};
    unsigned int word;
    unsigned int depth;
    unsigned int mask;
    unsigned int bit;
    unsigned int new_state;
    unsigned int old_state;
    int output;
    IsaevPrefixMachine machine;
    for (word = 0U; word < 1024U; ++word) {
        isaev_prefix_reset(&machine);
        for (depth = 0U; depth < 10U; ++depth) {
            mask = 1U << (9U - depth);
            bit = ((word & mask) != 0U) ? 1U : 0U;
            old_state = machine.prefix_depth;
            assert(isaev_prefix_lookup(old_state, bit, &new_state, &output) == 0);
            assert(isaev_prefix_feed(&machine, bit) == output);
            assert(machine.prefix_depth == new_state);
            visited[old_state][bit] = 1U;
        }
    }
    for (old_state = 0U; old_state < 5U; ++old_state) {
        for (bit = 0U; bit < 2U; ++bit) {
            assert(visited[old_state][bit] == 1U);
        }
    }
}

static void test_counter(void)
{
    IsaevOnesMachine counter;
    unsigned int index;
    isaev_ones_reset(&counter);
    for (index = 1U; index <= 12U; ++index) {
        assert(isaev_ones_feed(&counter, 1U) == ((index % 6U) == 0U));
    }
    assert(isaev_ones_feed(&counter, 0U) == 1);
    assert(isaev_ones_feed(&counter, 2U) == -1);
}

int main(void)
{
    test_word("0101010", "0000101");
    test_word("11111111", "00000000");
    test_word("01010", "00001");
    test_edge_coverage();
    test_counter();
    (void)puts("PASS: detector edges 10/10; overlaps and modulo-six verified");
    return 0;
}
