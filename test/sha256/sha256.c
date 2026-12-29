/* SPDX-License-Identifier: MIT
 *
 * libshrincs - formally verified SHRINCS implementations.
 * Copyright (c) 2026 remix7531 <remix7531@mailbox.org>
 */

#include "common.h"
#include "sha256.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------- SHA-256 KATs ---------- */

static enum test_status test_sha256_empty(void)
{
    static const uint8_t e[32] = {0xe3, 0xb0, 0xc4, 0x42, 0x98, 0xfc, 0x1c, 0x14, 0x9a, 0xfb, 0xf4,
                                  0xc8, 0x99, 0x6f, 0xb9, 0x24, 0x27, 0xae, 0x41, 0xe4, 0x64, 0x9b,
                                  0x93, 0x4c, 0xa4, 0x95, 0x99, 0x1b, 0x78, 0x52, 0xb8, 0x55};
    uint8_t got[32];
    shrincs_sha256(got, (const uint8_t *)"", 0);
    return memcmp(got, e, 32) == 0 ? T_OK : T_FAIL;
}

static enum test_status test_sha256_abc(void)
{
    static const uint8_t e[32] = {0xba, 0x78, 0x16, 0xbf, 0x8f, 0x01, 0xcf, 0xea, 0x41, 0x41, 0x40,
                                  0xde, 0x5d, 0xae, 0x22, 0x23, 0xb0, 0x03, 0x61, 0xa3, 0x96, 0x17,
                                  0x7a, 0x9c, 0xb4, 0x10, 0xff, 0x61, 0xf2, 0x00, 0x15, 0xad};
    uint8_t got[32];
    shrincs_sha256(got, (const uint8_t *)"abc", 3);
    return memcmp(got, e, 32) == 0 ? T_OK : T_FAIL;
}

/* ---------- Long-message length-field test ---------- */

/* A small, self-contained SHA-256 used only as a reference for the test below.
   It deliberately shares no code with src/sha256.c, uses a full 64-word
   schedule, and only handles messages made of zero bytes (that is all the
   long-message test needs, and it avoids needing a huge buffer). */

static const uint32_t ref_k[64] = {
    0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
    0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
    0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
    0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u, 0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
    0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
    0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
    0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
    0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, 0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u};

static uint32_t ref_rotr(uint32_t x, unsigned n)
{
    return (x >> n) | (x << (32u - n));
}

static void ref_compress(uint32_t h[8], const uint8_t *blk)
{
    uint32_t w[64];
    for (size_t t = 0; t < 16; t++) {
        w[t] = ((uint32_t)blk[4 * t] << 24) | ((uint32_t)blk[(4 * t) + 1] << 16) |
               ((uint32_t)blk[(4 * t) + 2] << 8) | (uint32_t)blk[(4 * t) + 3];
    }
    for (size_t t = 16; t < 64; t++) {
        uint32_t s0 = ref_rotr(w[t - 15], 7) ^ ref_rotr(w[t - 15], 18) ^ (w[t - 15] >> 3);
        uint32_t s1 = ref_rotr(w[t - 2], 17) ^ ref_rotr(w[t - 2], 19) ^ (w[t - 2] >> 10);
        w[t] = w[t - 16] + s0 + w[t - 7] + s1;
    }
    uint32_t a = h[0];
    uint32_t b = h[1];
    uint32_t c = h[2];
    uint32_t d = h[3];
    uint32_t e = h[4];
    uint32_t f = h[5];
    uint32_t g = h[6];
    uint32_t hh = h[7];
    for (size_t t = 0; t < 64; t++) {
        uint32_t bs1 = ref_rotr(e, 6) ^ ref_rotr(e, 11) ^ ref_rotr(e, 25);
        uint32_t ch = (e & f) ^ (~e & g);
        uint32_t t1 = hh + bs1 + ch + ref_k[t] + w[t];
        uint32_t bs0 = ref_rotr(a, 2) ^ ref_rotr(a, 13) ^ ref_rotr(a, 22);
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t t2 = bs0 + maj;
        hh = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;
    }
    h[0] += a;
    h[1] += b;
    h[2] += c;
    h[3] += d;
    h[4] += e;
    h[5] += f;
    h[6] += g;
    h[7] += hh;
}

/* SHA-256 of `nbytes` zero bytes, without ever materialising the message. */
static void ref_sha256_zeros(uint8_t out[32], uint64_t nbytes)
{
    uint32_t h[8] = {0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
                     0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u};
    uint8_t zero_block[64];
    uint8_t tail[128];
    uint64_t nblocks = nbytes / 64;
    size_t rem = (size_t)(nbytes % 64);
    uint64_t bits = nbytes * 8u;
    size_t tlen = rem < 56 ? 64 : 128;

    memset(zero_block, 0, sizeof zero_block);
    memset(tail, 0, sizeof tail);
    for (uint64_t i = 0; i < nblocks; i++) {
        ref_compress(h, zero_block);
    }
    tail[rem] = 0x80;
    for (size_t i = 0; i < 8; i++) {
        tail[tlen - 1 - i] = (uint8_t)(bits >> (8 * i));
    }
    ref_compress(h, tail);
    if (tlen == 128) {
        ref_compress(h, tail + 64);
    }
    for (size_t i = 0; i < 8; i++) {
        out[4 * i] = (uint8_t)(h[i] >> 24);
        out[(4 * i) + 1] = (uint8_t)(h[i] >> 16);
        out[(4 * i) + 2] = (uint8_t)(h[i] >> 8);
        out[(4 * i) + 3] = (uint8_t)h[i];
    }
}

/* The message length is appended to the padding as a 64-bit bit count. Every
   message below 2^29 bytes has a zero high half, so the CAVS vectors cannot
   notice a mistake there. Hash 2^29 + 3 zero bytes (bit length just above
   2^32, so both halves are nonzero) and compare with the reference above.
   calloc'd memory is normally backed by untouched zero pages, so this costs
   little real memory. If the allocation fails, the test is skipped. */
static enum test_status test_sha256_length_high_half(void)
{
    uint8_t small_buf[200];
    uint8_t want[32];
    uint8_t got[32];

    /* Sanity-check the reference against the library on short inputs, so a
       bug in the reference cannot hide a bug in the library. */
    memset(small_buf, 0, sizeof small_buf);
    for (size_t n = 0; n <= sizeof small_buf; n++) {
        ref_sha256_zeros(want, n);
        shrincs_sha256(got, small_buf, n);
        if (memcmp(got, want, 32) != 0) {
            return T_FAIL;
        }
    }

    size_t len = ((size_t)1 << 29) + 3;
    uint8_t *big = calloc(len, 1);
    if (!big) {
        (void)printf("  (skipping long message: could not allocate %zu bytes)\n", len);
        return T_OK;
    }
    ref_sha256_zeros(want, (uint64_t)len);
    shrincs_sha256(got, big, len);
    free(big);
    return memcmp(got, want, 32) == 0 ? T_OK : T_FAIL;
}

/* ---------- NIST CAVS .rsp parser ---------- */

static int hex_nibble(unsigned char c)
{
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return 10 + (c - 'a');
    }
    if (c >= 'A' && c <= 'F') {
        return 10 + (c - 'A');
    }
    return -1;
}

/* Decode `n` bytes of hex from `src` into `dst`. Returns -1 on any non-hex char
   (catches truncated CAVS lines). */
static int hex_decode(const char *src, uint8_t *dst, size_t n)
{
    for (size_t i = 0; i < n; i++) {
        int hi = hex_nibble((unsigned char)src[2 * i]);
        int lo = hex_nibble((unsigned char)src[(2 * i) + 1]);
        if (hi < 0 || lo < 0) {
            return -1;
        }
        dst[i] = (uint8_t)((hi << 4) | lo);
    }
    return 0;
}

/* Parse a NIST CAVS .rsp file and run every Len/Msg/MD triple through shrincs_sha256.
   Returns the number of vectors checked via *out, and:
     -1 = parse error / digest mismatch
      0 = file not present
      1 = all vectors checked. */
static int run_sha256_cavs(const char *path, int *out)
{
    *out = 0;
    FILE *f = fopen(path, "r");
    if (!f) {
        return 0;
    }

    char *line = NULL;
    size_t line_cap = 0;
    uint8_t *msg = NULL;
    size_t msg_cap = 0;
    size_t cur_len = 0;
    int rc = 1;
    int count = 0;

    ssize_t n;
    while ((n = getline(&line, &line_cap, f)) > 0) {
        if (line[0] == '#' || line[0] == '\n' || line[0] == '[') {
            continue;
        }
        if (strncmp(line, "Len = ", 6) == 0) {
            char *end = NULL;
            unsigned long bits = strtoul(line + 6, &end, 10);
            if (end == line + 6 || (*end != '\0' && *end != '\n' && *end != '\r')) {
                rc = -1;
                break;
            }
            cur_len = bits / 8;
            if (cur_len > msg_cap) {
                uint8_t *p = realloc(msg, cur_len);
                if (!p) {
                    rc = -1;
                    break;
                }
                msg = p;
                msg_cap = cur_len;
            }
        } else if (strncmp(line, "Msg = ", 6) == 0) {
            if (cur_len && hex_decode(line + 6, msg, cur_len)) {
                rc = -1;
                break;
            }
        } else if (strncmp(line, "MD = ", 5) == 0) {
            uint8_t expected[32];
            if (hex_decode(line + 5, expected, 32)) {
                rc = -1;
                break;
            }
            uint8_t got[32];
            /* msg is still NULL before the first realloc; the Len = 0
               vectors never trigger one, and shrincs_sha256 requires a
               real pointer even at inlen == 0. */
            shrincs_sha256(got, cur_len ? msg : (const uint8_t *)"", cur_len);
            if (memcmp(got, expected, 32) != 0) {
                rc = -1;
                break;
            }
            count++;
        }
    }
    free(msg);
    free(line);
    (void)fclose(f);
    *out = count;
    return rc;
}

int run_sha256_tests(void)
{
    int failures = 0;
    (void)printf("sha256\n");
    RUN(test_sha256_empty);
    RUN(test_sha256_abc);
    RUN(test_sha256_length_high_half);

    static const struct {
        const char *name;
        const char *path;
    } cavs[] = {
        {"test_sha256_cavs_short", "test/sha256/vectors/SHA256ShortMsg.rsp"},
        {"test_sha256_cavs_long", "test/sha256/vectors/SHA256LongMsg.rsp"},
    };
    for (size_t i = 0; i < sizeof cavs / sizeof cavs[0]; i++) {
        int kat_n = 0;
        int rc = run_sha256_cavs(cavs[i].path, &kat_n);
        if (rc == 0) {
            (void)printf("  %-28s ... SKIP (file not present)\n", cavs[i].name);
        } else if (rc == 1 && kat_n > 0) {
            (void)printf("  %-28s ... ok (%d vectors)\n", cavs[i].name, kat_n);
        } else {
            (void)printf("  %-28s ... FAIL (after %d ok)\n", cavs[i].name, kat_n);
            failures++;
        }
    }
    return failures;
}
