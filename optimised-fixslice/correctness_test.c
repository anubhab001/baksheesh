// BAKSHEESH fixsliced code (GIFT heritage) checked against the test cases of the specification.

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "baksheesh_gift_fixslice.h"

// Known-answer vectors from the BAKSHEESH specification (32-hex-char = 16 bytes, most significant byte first).
// Vectors 2 and 3 are asymmetric, so any byte-order mismatch is detected.
typedef struct { const char* key; const char* plaintext; const char* ciphertext; } kat_t;

static const kat_t kats[] = {
    {"00000000000000000000000000000000", "00000000000000000000000000000000", "c002be5e64c78a72ab9a3439518352aa"},
    {"00000000000000000000000000000000", "00000000000000000000000000000007", "6f7d7746eaf0d97a154079f6bd846438"},
    {"00000000000000000000000000000000", "70000000000000000000000000000000", "1ba3363734c09a29f67c23bbb2cccc05"},
    {"00000000000000000000000000000000", "44444444444444444444444444444444", "7ad3303667b2af6deef434dd110d7fb8"},
    {"ffffffffffffffffffffffffffffffff", "11111111111111111111111111111111", "806f0cf45b94f0370206975fe78ac10f"},
    {"76543210032032032032032032032032", "789a789a789a789a789a789a789a789a", "ae654b5333b876584f8e8dd54f4e490a"},
    {"23023023023023023023023001234567", "b6e4789ab6e4789ab6e4789ab6e4789a", "3dbbdf7fe254cc0be396a753442dccad"},
    {"5920effb52bc61e33a98425321e76915", "e6517531abf63f3d7805e126943a081c", "fc7e61fee3d587308ca7bc594ebf3244"},
    {"d9bb750877be6eebc339a2258c874fc9", "3325cfadce142135242f8e04752614ab", "78fa7c910c25b1ddceb844739a240ce7"},
    {"25798b6c2b24cd83281de76786213b86", "57cf5777053928343047ebe8dbfc374f", "4555be58a9bc4fafbc2b8fb3b88886a0"}
};
#define NUM_KATS ((int)(sizeof(kats) / sizeof(kats[0])))

typedef int (*encrypt_fn)(u8*, const u8*, u32, const u32*);
typedef void (*keyschedule_fn)(const u8*, u32*);

static void hex_to_bytes(const char* hex, uint8_t* out) {
    for (int i = 0; i < 16; i++) { unsigned v; sscanf(hex + 2 * i, "%2x", &v); out[i] = (uint8_t)v; }
}

// Run all KAT vectors for one cipher variant; return the number that passed.
static int test_variant(const char* name, keyschedule_fn ks, encrypt_fn enc) {
    int passed = 0;
    for (int t = 0; t < NUM_KATS; t++) {
        uint8_t key[16], pt[16], ct[16];
        uint32_t rkey[144];
        char got[33];
        hex_to_bytes(kats[t].key, key);
        hex_to_bytes(kats[t].plaintext, pt);
        ks(key, rkey);
        enc(ct, pt, 16, rkey);
        for (int i = 0; i < 16; i++) sprintf(got + 2 * i, "%02x", ct[i]);
        int ok = strcmp(got, kats[t].ciphertext) == 0;
        passed += ok;
        if (!ok)
            printf("  [%s] vector %d FAIL: got %s expected %s\n", name, t + 1, got, kats[t].ciphertext);
    }
    printf("%-22s %s (%d/%d vectors)\n", name, passed == NUM_KATS ? "PASS" : "FAIL", passed, NUM_KATS);
    return passed == NUM_KATS;
}

int main(void) {
    printf("=== BAKSHEESH Fixslice Known-Answer Tests ===\n");
    printf("(%d spec vectors, including the asymmetric pt=00..07 and pt=70..00)\n\n", NUM_KATS);

    int all_ok = 1;
    all_ok &= test_variant("BAKSHEESH-GIFT", baksheesh_gift_keyschedule, baksheesh_gift_encrypt_ecb);

    printf("\n=== TEST SUMMARY ===\n");
    if (all_ok) {
        printf("Every known-answer vector reproduced.\n");
        return 0;
    }
    printf("Some vectors failed.\n");
    return 1;
}
