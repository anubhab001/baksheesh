/****************************************************************************
* Fully unrolled ARMv7-M (Cortex-M4) assembly of the BAKSHEESH encryption of
* one block, fixsliced, with the round keys of baksheesh.c (key schedule in
* C, baksheesh_ks.h).
*
* Packing, unpacking, swapmove/nibror macros and the linear layer are taken
* from the armcortexm_fast GIFT-128 code of A. Adomnicai and T. Peyrin
* (https://github.com/aadomn/gift). Differences: the SBox, four round-key
* words per round (whitening key and constants are in the round keys), and
* the delayed rotations of the GIFT code are merged into the round-key
* additions.
****************************************************************************/
.syntax unified
.thumb

.macro swpmv    out0, out1, in0, in1, m, n, tmp
    eor     \tmp, \in1, \in0, lsr \n
    and     \tmp, \m
    eor     \out1, \in1, \tmp
    eor     \out0, \in0, \tmp, lsl \n
.endm

.macro nibror   out, in, m0, m1, n0, n1, tmp
    and     \tmp, \m0, \in, lsr \n0
    and     \out, \in, \m1
    orr     \out, \tmp, \out, lsl \n1
.endm

/* SBox 306DB58ECF924A71 without its constant (in the round keys): inputs x_i in
   x0..x3 (x0 = least significant bit of the nibble), outputs y0 -> x3, y1 -> x1,
   y2 -> x2, y3 -> x0. 10 instructions, in place, temporaries r5 and r7. */
.macro sbox_baksheesh x0, x1, x2, x3
    and     r5, \x2, \x1
    eor     r5, \x0, r5             // t1
    eor     \x0, \x2, \x3           // t3
    and     r7, \x2, r5
    eor     r7, \x1, r7             // t5
    eor     \x1, r5, \x3            // y1
    eor     \x3, r7, \x1            // y0
    eor     \x2, \x3, r5            // y2
    and     r5, r5, r7
    eor     \x0, \x0, r5            // y3
.endm

.macro ldkey
    ldr.w   r5, [r1], #4
    ldr.w   r6, [r1], #4
    ldr.w   r7, [r1], #4
    ldr.w   r8, [r1], #4
.endm

/* s0..s3 are the registers holding C state s[0..3] */
.macro quintuple sb, s0, s1, s2, s3
    // round 0
    \sb     \s0, \s1, \s2, \s3
    nibror  \s3, \s3, r4, r2, 1, 3, r8
    nibror  \s2, \s2, r2, r4, 3, 1, r8
    orr     r14, r2, r2, lsl #1                 // 0x33333333
    nibror  \s1, \s1, r14, r14, 2, 2, r8
    ldkey
    eor     \s0, \s0, r5
    eor     \s1, \s1, r6
    eor     \s2, \s2, r7
    eor     \s3, \s3, r8
    // round 1
    \sb     \s3, \s1, \s2, \s0
    mvn     r14, r3, lsl #12                    // 0x0fff0fff
    nibror  \s0, \s0, r14, r3,  4,  12, r8      // HALF_ROR_4
    nibror  \s2, \s2, r3,  r14, 12,  4, r8      // HALF_ROR_12
    rev16   \s1, \s1                            // HALF_ROR_8
    ldkey
    eor     \s0, \s0, r5
    eor     \s1, \s1, r6
    eor     \s2, \s2, r7
    eor     \s3, \s3, r8
    // round 2 (ROR 16 of s2, s3 merged into the key addition)
    \sb     \s0, \s1, \s2, \s3
    orr     r14, r2, r2, lsl #2                 // 0x55555555
    swpmv   \s1, \s1, \s1, \s1, r14, #1, r8
    eor     r8, \s3, \s3, lsr #1
    and     r8, r8, r14, lsr #16
    eor     \s3, \s3, r8
    eor     \s3, \s3, r8, lsl #1
    eor     r8, \s2, \s2, lsr #1
    and     r8, r8, r14, lsl #16
    eor     \s2, \s2, r8
    eor     \s2, \s2, r8, lsl #1
    ldkey
    eor     \s0, \s0, r5
    eor     \s1, \s1, r6
    eor     \s2, r7, \s2, ror #16
    eor     \s3, r8, \s3, ror #16
    // round 3
    \sb     \s3, \s1, \s2, \s0
    eor     r14, r3, r3, lsl #8                 // 0x0f0f0f0f
    nibror  \s1, \s1, r14, r14, #4, #4, r8
    orr     r14, r14, r14, lsl #2               // 0x3f3f3f3f
    mvn     r8, r14, lsr #6
    nibror  \s2, \s2, r14, r8, #2, #6, r5
    nibror  \s0, \s0, r8, r14, #6, #2, r8
    ldkey
    eor     \s0, \s0, r5
    eor     \s1, \s1, r6
    eor     \s2, \s2, r7
    eor     \s3, \s3, r8
    // round 4 (rotations merged; s0 <-> s3 swap is a register renaming)
    \sb     \s0, \s1, \s2, \s3
    ldkey
    eor     \s3, r5, \s3, ror #24               // new s0
    eor     \s1, r6, \s1, ror #16
    eor     \s2, r7, \s2, ror #8
    eor     \s0, \s0, r8                        // new s3
.endm

.macro pack_block
    ldm         r2, {r4-r7}
    rev         r4, r4
    rev         r5, r5
    rev         r6, r6
    rev         r7, r7
    uxth        r8, r5
    uxth        r9, r7
    orr         r9, r9, r8, lsl #16
    uxth        r8, r5, ror #16
    uxth        r10, r7, ror #16
    orr         r10, r10, r8, lsl #16
    uxth        r8, r4
    uxth        r11, r6
    orr         r11, r11, r8, lsl #16
    uxth        r8, r4, ror #16
    uxth        r12, r6, ror #16
    orr         r12, r12, r8, lsl #16
    movw        r2, #0x0a0a
    movt        r2, #0x0a0a
    swpmv       r9,  r9,  r9,  r9,  r2, #3, r3
    swpmv       r10, r10, r10, r10, r2, #3, r3
    swpmv       r11, r11, r11, r11, r2, #3, r3
    swpmv       r12, r12, r12, r12, r2, #3, r3
    movw        r2, #0x00cc
    movt        r2, #0x00cc
    swpmv       r9,  r9,  r9,  r9,  r2, #6, r3
    swpmv       r10, r10, r10, r10, r2, #6, r3
    swpmv       r11, r11, r11, r11, r2, #6, r3
    swpmv       r12, r12, r12, r12, r2, #6, r3
    movw        r2, #0x000f
    movt        r2, #0x000f
    swpmv       r9,  r10, r9,  r10, r2, #4,  r3
    swpmv       r9,  r11, r9,  r11, r2, #8,  r3
    swpmv       r9,  r12, r9,  r12, r2, #12, r3
    lsl         r2, r2, #4
    swpmv       r10, r11, r10, r11, r2, #4,  r3
    swpmv       r10, r12, r10, r12, r2, #8,  r3
    lsl         r2, r2, #4
    swpmv       r11, r12, r11, r12, r2, #4,  r3
    // packed state = r9..r12; whitening key
    ldkey
    eor         r9,  r9,  r5
    eor         r10, r10, r6
    eor         r11, r11, r7
    eor         r12, r12, r8
    mov         r3, r2, lsr #8              // r3 <- 0x000f000f
    movw        r2, #0x1111
    movt        r2, #0x1111                 // r2 <- 0x11111111
    mvn         r4, r2, lsl #3              // r4 <- 0x77777777
.endm

/* p0..p3: registers holding the state words s[0..3] */
.macro unpack_block p0, p1, p2, p3
    movw        r2, #0x0f00
    movt        r2, #0x0f00
    swpmv       \p2, \p3, \p2, \p3, r2, #4,  r3
    lsr         r2, r2, #4
    swpmv       \p1, \p3, \p1, \p3, r2, #8,  r3
    swpmv       \p1, \p2, \p1, \p2, r2, #4,  r3
    lsr         r2, r2, #4
    swpmv       \p0, \p3, \p0, \p3, r2, #12, r3
    swpmv       \p0, \p2, \p0, \p2, r2, #8,  r3
    swpmv       \p0, \p1, \p0, \p1, r2, #4,  r3
    movw        r2, #0x00cc
    movt        r2, #0x00cc
    swpmv       \p0, \p0, \p0, \p0, r2, #6, r3
    swpmv       \p1, \p1, \p1, \p1, r2, #6, r3
    swpmv       \p2, \p2, \p2, \p2, r2, #6, r3
    swpmv       \p3, \p3, \p3, \p3, r2, #6, r3
    movw        r2, #0x0a0a
    movt        r2, #0x0a0a
    swpmv       \p0, \p0, \p0, \p0, r2, #3, r3
    swpmv       \p1, \p1, \p1, \p1, r2, #3, r3
    swpmv       \p2, \p2, \p2, \p2, r2, #3, r3
    swpmv       \p3, \p3, \p3, \p3, r2, #3, r3
    lsr         r4, \p3, #16
    lsr         r5, \p2, #16
    orr         r4, r5, r4, lsl #16
    lsr         r5, \p1, #16
    lsr         r6, \p0, #16
    orr         r5, r6, r5, lsl #16
    lsl         r6, \p3, #16
    lsl         r7, \p2, #16
    orr         r6, r6, r7, lsr #16
    lsl         r7, \p1, #16
    lsl         r8, \p0, #16
    orr         r7, r7, r8, lsr #16
    rev         r4, r4
    rev         r5, r5
    rev         r6, r6
    rev         r7, r7
    stm         r0, {r4-r7}
.endm

.text
.align 2
@ void baksheesh_encrypt_block(u8 *out, const u32 *rk, const u8 *in)
.global baksheesh_encrypt_block
.type   baksheesh_encrypt_block,%function
baksheesh_encrypt_block:
    push        {r2-r12,r14}
    pack_block
    quintuple   sbox_baksheesh, r9, r10, r11, r12
    quintuple   sbox_baksheesh, r12, r10, r11, r9
    quintuple   sbox_baksheesh, r9, r10, r11, r12
    quintuple   sbox_baksheesh, r12, r10, r11, r9
    quintuple   sbox_baksheesh, r9, r10, r11, r12
    quintuple   sbox_baksheesh, r12, r10, r11, r9
    quintuple   sbox_baksheesh, r9, r10, r11, r12
    // s = (r12, r10, r11, r9)
    unpack_block r12, r10, r11, r9
    pop         {r2-r12,r14}
    bx          lr
