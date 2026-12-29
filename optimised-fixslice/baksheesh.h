/* Fixsliced BAKSHEESH, one block, 35 rounds. Key, plaintext and ciphertext are 16 bytes,
 * most significant byte first (as the hexadecimal strings of the test cases). */
#ifndef BAKSHEESH_H_
#define BAKSHEESH_H_

typedef unsigned char u8;
typedef unsigned int u32;

#define BAKSHEESH_RK_WORDS 144 /* 4 words for the whitening key and for each round */

/* C (baksheesh.c) */
void baksheesh_keyschedule(u32 *rk, const u8 *key);
void baksheesh_c_encrypt_block(u8 *out, const u32 *rk, const u8 *in);

/* Cortex-M4 assembly (baksheesh_fast.s), same round keys */
void baksheesh_encrypt_block(u8 *out, const u32 *rk, const u8 *in);

#endif
