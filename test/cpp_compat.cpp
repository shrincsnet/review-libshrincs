/* SPDX-License-Identifier: MIT
 *
 * libshrincs - formally verified SHRINCS implementations.
 * Copyright (c) 2026 remix7531 <remix7531@mailbox.org>
 *
 * Compile-only check that include/shrincs.h is valid C++.
 * Build with: g++ -std=c++11 -Wall -Wextra -Iinclude -c test/cpp_compat.cpp
 */

#include <shrincs.h>

static_assert(SHRINCS_WOTS_SIG_BYTES == 2 + 32 * 16, "signature size");

int shrincs_cpp_compat_check(void)
{
    uint8_t pk[SHRINCS_WOTS_PK_BYTES] = {0};
    uint8_t sig[SHRINCS_WOTS_SIG_BYTES] = {0};
    uint8_t msg[SHRINCS_WOTS_MSG_BYTES] = {0};
    uint8_t sk_seed[SHRINCS_WOTS_SK_SEED_BYTES] = {0};
    uint8_t pk_seed[SHRINCS_WOTS_PK_SEED_BYTES] = {0};

    /* Take addresses only; this file is never linked or run. */
    void (*gen)(uint8_t *, const uint8_t *, const uint8_t *, uint8_t, uint64_t, bool, uint8_t) =
        shrincs_wots_c_pubkey_gen;
    int (*sign)(uint8_t *, const uint8_t *, const uint8_t *, const uint8_t *, uint8_t, uint64_t,
                bool, uint8_t) = shrincs_wots_c_sign;
    int (*recover)(uint8_t *, const uint8_t *, const uint8_t *, const uint8_t *, uint8_t,
                   uint64_t) = shrincs_wots_c_pubkey_from_sig;

    (void)gen;
    (void)sign;
    (void)recover;
    (void)pk;
    (void)sig;
    (void)msg;
    (void)sk_seed;
    (void)pk_seed;
    return SHRINCS_OK;
}
