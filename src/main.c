#include "isaev_detector.h"
#include <stdio.h>

int main(int argc, char **argv)
{
    IsaevPrefixMachine detector;
    IsaevOnesMachine counter;
    const char *cursor;
    int hit;
    int divisible;

    if (argc != 2) {
        (void)fprintf(stderr, "Usage: detector <bit-string>\n");
        return 2;
    }
    isaev_prefix_reset(&detector);
    isaev_ones_reset(&counter);
    cursor = argv[1];
    while (*cursor != '\0') {
        if ((*cursor != '0') && (*cursor != '1')) {
            (void)fprintf(stderr, "Only zeroes and ones are allowed\n");
            return 2;
        }
        hit = isaev_prefix_feed(&detector, (unsigned int)(*cursor - '0'));
        divisible = isaev_ones_feed(&counter, (unsigned int)(*cursor - '0'));
        (void)printf("%c: match=%d, prefix=q%u, mod6=%u, divisible=%d\n",
                     *cursor, hit, detector.prefix_depth, counter.residue, divisible);
        ++cursor;
    }
    return 0;
}
