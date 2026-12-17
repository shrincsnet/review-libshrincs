/* SPDX-License-Identifier: MIT
 *
 * libshrincs - formally verified SHRINCS implementations.
 * Copyright (c) 2026 remix7531 <remix7531@mailbox.org>
 */

/* Constant-time check for the secret-consuming WOTS+C entry points
   (shrincs_wots_c_pubkey_gen and shrincs_wots_c_sign) via the ctgrind technique
   (https://github.com/agl/ctgrind). These are the only API functions that read
   sk_seed; shrincs_wots_c_pubkey_from_sig sees only public inputs.

   Note: shrincs_wots_c_sign's grinding loop trip-count depends on msg, but msg is
   public (left defined below), so this does not leak sk_seed.

   sk_seed is initialized to a real value, then marked "undefined" for valgrind's
   memcheck. Any branch or memory address computed from those bytes will trip a
   "Conditional jump or move depends on uninitialised value" error, which
   --error-exitcode=1 promotes to a non-zero exit. */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <memcheck.h>

#include "shrincs.h"

int main(void)
{
    uint8_t sk_seed[SHRINCS_WOTS_SK_SEED_BYTES];
    uint8_t pk_seed[SHRINCS_WOTS_PK_SEED_BYTES];
    uint8_t msg[SHRINCS_WOTS_MSG_BYTES];
    uint8_t sig[SHRINCS_WOTS_SIG_BYTES];
    uint8_t pk[SHRINCS_WOTS_PK_BYTES];

    memset(pk_seed, 0xA5, sizeof pk_seed);
    memset(msg, 0x5A, sizeof msg);
    memset(sk_seed, 0x42, sizeof sk_seed);

    /* Valid leaf positions and tree shapes: both ends of each address field,
       a mid-range balanced leaf and an unbalanced one. The position and the
       shape of the tree are public. */
    static const struct {
        uint8_t node_height;
        uint64_t node_index;
        bool balanced;
        uint8_t tree_depth;
    } cases[] = {
        {0, 0, false, 0},
        {255, UINT64_MAX, true, 255},
        {3, 0x0123456789abcdefULL, true, 1},
        {7, 5, false, 0},
    };

    for (size_t c = 0; c < sizeof cases / sizeof cases[0]; c++) {
        VALGRIND_MAKE_MEM_UNDEFINED(sk_seed, sizeof sk_seed);

        /* shrincs_wots_c_pubkey_gen reads sk_seed. */
        shrincs_wots_c_pubkey_gen(pk, sk_seed, pk_seed, cases[c].node_height,
                                  cases[c].node_index, cases[c].balanced,
                                  cases[c].tree_depth);

        /* shrincs_wots_c_sign reads sk_seed. */
        if (shrincs_wots_c_sign(sig, msg, sk_seed, pk_seed, cases[c].node_height,
                                cases[c].node_index, cases[c].balanced,
                                cases[c].tree_depth) != 0)
            return 1;

        /* Outputs are secret-derived; mark them defined so the sink below
           doesn't itself trigger a use-of-uninit report. */
        VALGRIND_MAKE_MEM_DEFINED(pk, sizeof pk);
        VALGRIND_MAKE_MEM_DEFINED(sig, sizeof sig);

        /* Keep the calls from being optimized away. */
        volatile uint8_t sink = 0;
        for (size_t i = 0; i < sizeof pk; i++)
            sink ^= pk[i];
        for (size_t i = 0; i < sizeof sig; i++)
            sink ^= sig[i];
        (void)sink;
    }

    return 0;
}
