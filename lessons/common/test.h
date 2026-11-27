/*
 * test.h: a minimal unit-test "framework" (about 40 lines, no dependencies).
 *
 *   #include "test.h"
 *   static void test_add(void) { CHECK_EQ(add(2, 2), 4); }
 *   int main(void) { RUN(test_add); return TEST_REPORT(); }
 *
 * Read it! Everything here is plain C preprocessor: # turns an argument into a
 * string, __FILE__/__LINE__ are filled in by the compiler.
 */
#ifndef TEST_H
#define TEST_H

#include <stdio.h>
#include <string.h>

static int test_checks_run;
static int test_checks_failed;

#define CHECK(cond)                                                            \
    do {                                                                       \
        test_checks_run++;                                                     \
        if (!(cond)) {                                                         \
            test_checks_failed++;                                              \
            fprintf(stderr, "  %s:%d: CHECK(%s) failed\n", __FILE__, __LINE__, \
                    #cond);                                                    \
        }                                                                      \
    } while (0)

/* Compares as unsigned long long and prints both sides in hex and decimal. */
#define CHECK_EQ(actual, expected)                                             \
    do {                                                                       \
        unsigned long long a_ = (unsigned long long)(actual);                  \
        unsigned long long e_ = (unsigned long long)(expected);                \
        test_checks_run++;                                                     \
        if (a_ != e_) {                                                        \
            test_checks_failed++;                                              \
            fprintf(stderr,                                                    \
                    "  %s:%d: %s == %s failed\n"                               \
                    "      actual   0x%llx (%llu)\n"                           \
                    "      expected 0x%llx (%llu)\n",                          \
                    __FILE__, __LINE__, #actual, #expected, a_, a_, e_, e_);   \
        }                                                                      \
    } while (0)

#define CHECK_STR(actual, expected) CHECK(strcmp((actual), (expected)) == 0)

#define RUN(test_fn)                                                           \
    do {                                                                       \
        int before_ = test_checks_failed;                                      \
        test_fn();                                                             \
        printf("%s %s\n", test_checks_failed == before_ ? "[PASS]" : "[FAIL]", \
               #test_fn);                                                      \
    } while (0)

#define TEST_REPORT()                                                          \
    (printf("\n%d checks, %d failed\n", test_checks_run, test_checks_failed),  \
     test_checks_failed != 0)

#endif /* TEST_H */
