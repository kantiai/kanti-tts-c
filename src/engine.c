/* The voice engine, with the arithmetic it needs, whatever flags the project uses. */
#if defined(_MSC_VER) && !defined(__clang__)
#define __attribute__(x)
#pragma float_control(precise, on)
#pragma fp_contract(off)
#elif defined(__clang__)
#pragma clang fp contract(off)
#elif defined(__GNUC__)
#pragma GCC optimize("no-fast-math", "fp-contract=off", "wrapv", "no-strict-aliasing")
#endif
#define KT_WEIGHTS "kt_weights.h"
#include "../engine/kt.c"
