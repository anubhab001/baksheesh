/* Fixsliced C implementation of BAKSHEESH.
 *
 * The 16 bytes are the state b_127 ... b_0, most significant byte first, nibble
 * w_i = b_{4i+3} ... b_{4i}; round key j is the key rotated right by j bits. On these bits
 * the bit permutation is the GIFT-128 one, so the packing, the unpacking and the linear
 * layer are those of the opt32 fixsliced GIFT-128 code of A. Adomnicai and T. Peyrin
 * (https://github.com/aadomn/gift). The round constants and the constant S[0] of the SBox
 * are folded into the round keys (baksheesh_ks.h).
 */
#include "baksheesh.h"

#define ROR32(x, n) (((x) >> (n)) | ((x) << (32 - (n))))

#define SWAPMOVE(a, b, mask, n) \
	tmp = (b ^ (a >> n)) & mask; \
	b ^= tmp; \
	a ^= (tmp << n);

static void packing(u32 *state, const u8 *input) {
	u32 tmp;
	state[0] = (input[6] << 24) | (input[7] << 16) | (input[14] << 8) | input[15];
	state[1] = (input[4] << 24) | (input[5] << 16) | (input[12] << 8) | input[13];
	state[2] = (input[2] << 24) | (input[3] << 16) | (input[10] << 8) | input[11];
	state[3] = (input[0] << 24) | (input[1] << 16) | (input[8] << 8) | input[9];
	SWAPMOVE(state[0], state[0], 0x0a0a0a0a, 3);
	SWAPMOVE(state[0], state[0], 0x00cc00cc, 6);
	SWAPMOVE(state[1], state[1], 0x0a0a0a0a, 3);
	SWAPMOVE(state[1], state[1], 0x00cc00cc, 6);
	SWAPMOVE(state[2], state[2], 0x0a0a0a0a, 3);
	SWAPMOVE(state[2], state[2], 0x00cc00cc, 6);
	SWAPMOVE(state[3], state[3], 0x0a0a0a0a, 3);
	SWAPMOVE(state[3], state[3], 0x00cc00cc, 6);
	SWAPMOVE(state[0], state[1], 0x000f000f, 4);
	SWAPMOVE(state[0], state[2], 0x000f000f, 8);
	SWAPMOVE(state[0], state[3], 0x000f000f, 12);
	SWAPMOVE(state[1], state[2], 0x00f000f0, 4);
	SWAPMOVE(state[1], state[3], 0x00f000f0, 8);
	SWAPMOVE(state[2], state[3], 0x0f000f00, 4);
}

static void unpacking(u8 *output, u32 *state) {
	u32 tmp;
	SWAPMOVE(state[2], state[3], 0x0f000f00, 4);
	SWAPMOVE(state[1], state[3], 0x00f000f0, 8);
	SWAPMOVE(state[1], state[2], 0x00f000f0, 4);
	SWAPMOVE(state[0], state[3], 0x000f000f, 12);
	SWAPMOVE(state[0], state[2], 0x000f000f, 8);
	SWAPMOVE(state[0], state[1], 0x000f000f, 4);
	SWAPMOVE(state[3], state[3], 0x00cc00cc, 6);
	SWAPMOVE(state[3], state[3], 0x0a0a0a0a, 3);
	SWAPMOVE(state[2], state[2], 0x00cc00cc, 6);
	SWAPMOVE(state[2], state[2], 0x0a0a0a0a, 3);
	SWAPMOVE(state[1], state[1], 0x00cc00cc, 6);
	SWAPMOVE(state[1], state[1], 0x0a0a0a0a, 3);
	SWAPMOVE(state[0], state[0], 0x00cc00cc, 6);
	SWAPMOVE(state[0], state[0], 0x0a0a0a0a, 3);
	output[0] = state[3] >> 24; output[1] = (state[3] >> 16) & 0xff;
	output[2] = state[2] >> 24; output[3] = (state[2] >> 16) & 0xff;
	output[4] = state[1] >> 24; output[5] = (state[1] >> 16) & 0xff;
	output[6] = state[0] >> 24; output[7] = (state[0] >> 16) & 0xff;
	output[8] = (state[3] >> 8) & 0xff; output[9] = state[3] & 0xff;
	output[10] = (state[2] >> 8) & 0xff; output[11] = state[2] & 0xff;
	output[12] = (state[1] >> 8) & 0xff; output[13] = state[1] & 0xff;
	output[14] = (state[0] >> 8) & 0xff; output[15] = state[0] & 0xff;
}

#define BYTE_ROR_2(x)  ((((x) >> 2) & 0x3f3f3f3f) | (((x) & 0x03030303) << 6))
#define BYTE_ROR_4(x)  ((((x) >> 4) & 0x0f0f0f0f) | (((x) & 0x0f0f0f0f) << 4))
#define BYTE_ROR_6(x)  ((((x) >> 6) & 0x03030303) | (((x) & 0x3f3f3f3f) << 2))
#define HALF_ROR_4(x)  ((((x) >> 4) & 0x0fff0fff) | (((x) & 0x000f000f) << 12))
#define HALF_ROR_8(x)  ((((x) >> 8) & 0x00ff00ff) | (((x) & 0x00ff00ff) << 8))
#define HALF_ROR_12(x) ((((x) >> 12) & 0x000f000f) | (((x) & 0x0fff0fff) << 4))
#define NIBBLE_ROR_1(x) ((((x) >> 1) & 0x77777777) | (((x) & 0x11111111) << 3))
#define NIBBLE_ROR_2(x) ((((x) >> 2) & 0x33333333) | (((x) & 0x33333333) << 2))
#define NIBBLE_ROR_3(x) ((((x) >> 3) & 0x11111111) | (((x) & 0x77777777) << 1))
#define SWAPMOVE1(x, mask) do { u32 t_ = ((x) ^ ((x) >> 1)) & (mask); \
	(x) ^= t_; (x) ^= t_ << 1; } while (0)

/* SBox 306DB58ECF924A71 without its constant (S ^ 3), 10 operations.
 * Input x_i in a_i (x_0 = least significant bit of the nibble); output as in the GIFT
 * fixsliced code: y0 -> a3, y1 -> a1, y2 -> a2, y3 -> a0. */
#define SBOX_BAKSHEESH(a0, a1, a2, a3) do {             \
	u32 t1_ = a0 ^ (a2 & a1), t3_ = a2 ^ a3;            \
	u32 t5_ = a1 ^ (a2 & t1_);                          \
	a1 = t1_ ^ a3;                                      \
	a3 = t5_ ^ a1;                                      \
	a2 = a3 ^ t1_;                                      \
	a0 = t3_ ^ (t1_ & t5_);                             \
} while (0)

#define ADDKEY(s, k) do { s[0] ^= (k)[0]; s[1] ^= (k)[1]; s[2] ^= (k)[2]; s[3] ^= (k)[3]; } while (0)

#define QUINTUPLE_ROUND(SB, s, rk) do {                 \
	SB(s[0], s[1], s[2], s[3]);                         \
	s[3] = NIBBLE_ROR_1(s[3]);                          \
	s[1] = NIBBLE_ROR_2(s[1]);                          \
	s[2] = NIBBLE_ROR_3(s[2]);                          \
	ADDKEY(s, (rk));                                    \
	SB(s[3], s[1], s[2], s[0]);                         \
	s[0] = HALF_ROR_4(s[0]);                            \
	s[1] = HALF_ROR_8(s[1]);                            \
	s[2] = HALF_ROR_12(s[2]);                           \
	ADDKEY(s, (rk) + 4);                                \
	SB(s[0], s[1], s[2], s[3]);                         \
	s[3] = ROR32(s[3], 16);                             \
	s[2] = ROR32(s[2], 16);                             \
	SWAPMOVE1(s[1], 0x55555555);                        \
	SWAPMOVE1(s[2], 0x00005555);                        \
	SWAPMOVE1(s[3], 0x55550000);                        \
	ADDKEY(s, (rk) + 8);                                \
	SB(s[3], s[1], s[2], s[0]);                         \
	s[0] = BYTE_ROR_6(s[0]);                            \
	s[1] = BYTE_ROR_4(s[1]);                            \
	s[2] = BYTE_ROR_2(s[2]);                            \
	ADDKEY(s, (rk) + 12);                               \
	SB(s[0], s[1], s[2], s[3]);                         \
	{ u32 t3_ = ROR32(s[3], 24);                        \
	  s[3] = s[0]; s[0] = t3_; }                        \
	s[1] = ROR32(s[1], 16);                             \
	s[2] = ROR32(s[2], 8);                              \
	ADDKEY(s, (rk) + 16);                               \
} while (0)

void baksheesh_c_encrypt_block(u8 *out, const u32 *rk, const u8 *in) {
	u32 s[4];
	packing(s, in);
	ADDKEY(s, rk);
	for (int i = 0; i < 7; i++)
		QUINTUPLE_ROUND(SBOX_BAKSHEESH, s, rk + 4 + 20 * i);
	unpacking(out, s);
}

#include "baksheesh_ks.h"
