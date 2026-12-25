#include <assert.h>
#include "args.h"

// This should match `--ab` and `--cd` and not `--abcd` or `--dcba`
//< --ab 1 --dc 2
int main(int argc, char **argv) {
    Args a = {0};
    const long *full1 = option_long(&a, "abcd", NULL);
    const long *prefix1 = option_long(&a, "ab", NULL);
    const long *prefix2 = option_long(&a, "dc", NULL);
    const long *full2 = option_long(&a, "dcba", NULL);

    int pos_args_len = parse_args(&a, argc, argv, NULL);
    assert(pos_args_len == 0);

    assert(*full1 == 0 && *full2 == 0 && *prefix1 == 1 && *prefix2 == 2);

    free_args(&a);
    return EXIT_SUCCESS;
}
