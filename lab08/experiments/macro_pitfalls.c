#include <stdio.h>

#define SQUARE_BAD(x) x * x
#define SQUARE(x) ((x) * (x))

#define IN_RANGE_BAD(x, lo, hi) x >= lo && x <= hi
#define IN_RANGE(x, lo, hi) (((x) >= (lo)) && ((x) <= (hi)))

static inline int square_i(int x)
{
    return x * x;
}

static inline int in_range_i(int x, int lo, int hi)
{
    return (x >= lo) && (x <= hi);
}

static int next_value(void)
{
    static int counter = 0;
    return ++counter;
}

int main(void)
{
    printf("SQUARE_BAD(2 + 3) = %d\n", SQUARE_BAD(2 + 3));
    printf("SQUARE(2 + 3)     = %d\n", SQUARE(2 + 3));

    int before = next_value();
    int r1 = SQUARE(next_value());
    int after = next_value();
    printf("SQUARE(next_value())   = %d, calls of next_value() = %d\n", r1, after - before - 1);

    before = next_value();
    int r2 = square_i(next_value());
    after = next_value();
    printf("square_i(next_value()) = %d, calls of next_value() = %d\n", r2, after - before - 1);

    printf("IN_RANGE_BAD(1 ? 5 : 50, 10, 20) = %d (expected 0)\n", IN_RANGE_BAD(1 ? 5 : 50, 10, 20));
    printf("IN_RANGE(1 ? 5 : 50, 10, 20)     = %d\n", IN_RANGE(1 ? 5 : 50, 10, 20));

    before = next_value();
    int r3 = IN_RANGE(next_value(), before, before + 1);
    after = next_value();
    printf("IN_RANGE(next_value(), b, b + 1)   = %d, calls of next_value() = %d\n", r3, after - before - 1);

    before = next_value();
    int r4 = in_range_i(next_value(), before, before + 1);
    after = next_value();
    printf("in_range_i(next_value(), b, b + 1) = %d, calls of next_value() = %d\n", r4, after - before - 1);

    return 0;
}
