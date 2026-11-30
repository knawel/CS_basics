/*
 * test_minilib.c: tests for minilib.c. Read them: they are the specification.
 *
 *   make test         all tests
 *   make asan && ./build/asan/test_minilib   same, with sanitizers
 *
 * The test macros come from ../common/test.h (about 40 lines; read it too).
 */
#include "minilib.h"
#include "test.h"

/* Number of elements in a REAL array (not a pointer, see pointers.c). */
#define COUNT(arr) (sizeof(arr) / sizeof((arr)[0]))

static void test_sum(void)
{
    int xs[] = {1, 2, 3, 4};
    CHECK_EQ(mini_sum(xs, COUNT(xs)), 10);

    int neg[] = {-5, 3};
    CHECK(mini_sum(neg, COUNT(neg)) == -2);   /* CHECK_EQ compares as unsigned; see test.h */

    CHECK_EQ(mini_sum(xs, 0), 0);             /* sum([]) == 0 */
    CHECK_EQ(mini_sum(xs + 2, 2), 7);         /* a "slice": xs[2:4] */
}

static void test_argmax(void)
{
    int xs[] = {3, 9, 2, 9, 1};
    CHECK_EQ(mini_argmax(xs, COUNT(xs)), 1);  /* first of the two 9s */

    int neg[] = {-7, -3, -10};
    CHECK_EQ(mini_argmax(neg, COUNT(neg)), 1);

    int one[] = {42};
    CHECK_EQ(mini_argmax(one, 1), 0);
}

static void test_reverse(void)
{
    int even[] = {1, 2, 3, 4};
    mini_reverse(even, COUNT(even));
    CHECK(even[0] == 4 && even[1] == 3 && even[2] == 2 && even[3] == 1);

    int odd[] = {1, 2, 3};
    mini_reverse(odd, COUNT(odd));
    CHECK(odd[0] == 3 && odd[1] == 2 && odd[2] == 1);

    int one[] = {7};
    mini_reverse(one, 1);
    CHECK_EQ(one[0], 7);

    int guard[] = {5, 6};
    mini_reverse(guard, 0);                   /* must not touch anything */
    CHECK(guard[0] == 5 && guard[1] == 6);
}

static void test_len(void)
{
    CHECK_EQ(mini_len("pico"), 4);
    CHECK_EQ(mini_len(""), 0);

    char buf[16] = "abc";                   /* the rest of buf is '\0' */
    CHECK_EQ(mini_len(buf), 3);
    CHECK_EQ(mini_len("a\0bc"), 1);           /* C stops at the first '\0' */
}

static void test_count(void)
{
    CHECK_EQ(mini_count("banana", 'a'), 3);
    CHECK_EQ(mini_count("banana", 'z'), 0);
    CHECK_EQ(mini_count("", 'a'), 0);
}

static void test_divmod(void)
{
    /* Floor division: q rounds towards minus infinity, r has b's sign. */
    static const int cases[][4] = {
        /*  a,  b,  q,  r */
        {   7,  2,  3,  1 },
        {  -7,  2, -4,  1 },
        {   7, -2, -4, -1 },
        {  -7, -2,  3, -1 },
        {   6,  3,  2,  0 },
        {  -6,  3, -2,  0 },
        {   0,  5,  0,  0 },
    };
    for (size_t i = 0; i < COUNT(cases); i++) {
        int q = 12345, r = 12345;
        mini_divmod(cases[i][0], cases[i][1], &q, &r);
        if (q != cases[i][2] || r != cases[i][3]) {
            fprintf(stderr, "  divmod(%d, %d): got (%d, %d), want (%d, %d)\n",
                    cases[i][0], cases[i][1], q, r, cases[i][2], cases[i][3]);
        }
        CHECK(q == cases[i][2] && r == cases[i][3]);
    }
}

static void test_parse_uint(void)
{
    unsigned int v = 999;
    CHECK(mini_parse_uint("42", &v));
    CHECK_EQ(v, 42);
    CHECK(mini_parse_uint("0", &v));
    CHECK_EQ(v, 0);
    CHECK(mini_parse_uint("007", &v));
    CHECK_EQ(v, 7);

    v = 999;
    CHECK(!mini_parse_uint("", &v));
    CHECK(!mini_parse_uint("4x2", &v));
    CHECK(!mini_parse_uint("-1", &v));
    CHECK(!mini_parse_uint(" 7", &v));
    CHECK_EQ(v, 999);                       /* failures must not touch *out */

    /* Stretch: uncomment. What does your version return for 2^32? Why? */
    /* CHECK(!mini_parse_uint("4294967296", &v)); */
}

int main(void)
{
    RUN(test_sum);
    RUN(test_argmax);
    RUN(test_reverse);
    RUN(test_len);
    RUN(test_count);
    RUN(test_divmod);
    RUN(test_parse_uint);
    return TEST_REPORT();
}
