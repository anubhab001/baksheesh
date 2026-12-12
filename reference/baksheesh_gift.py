"""
BAKSHEESH (GIFT heritage) under two descriptions of the same bit permutation.

Description A numbers the bits of a nibble least significant first and uses the GIFT-128 permutation table, so the round constant taps are 8, 13, 19, 35, 67 and 106. Description B numbers the bits most significant first and uses the table of the C++ code of Peng, Liu and Sun, https://github.com/SunLing134340/Supplementary_Material_BAKSHEESH/blob/main/main.cpp (which also runs the two permutations), so the taps are 11, 14, 16, 32, 64 and 105. The two descriptions are checked to give the same ciphertext on every test vector of the specification.
"""

from typing import List, Sequence

SBOX = (3, 0, 6, 13, 11, 5, 8, 14, 12, 15, 9, 2, 4, 10, 7, 1)

RC = (
    2, 33, 16, 9, 36, 19, 40, 53, 26, 13, 38, 51, 56, 61, 62, 31,
    14, 7, 34, 49, 24, 45, 54, 59, 28, 47, 22, 43, 20, 11, 4, 3, 32, 17, 8,
)

N_ROUNDS = 35

# Description A: GIFT-128 permutation, bit j of nibble i at index 4i + j
PERM_GIFT = (
    0, 33, 66, 99, 96, 1, 34, 67, 64, 97, 2, 35, 32, 65, 98, 3,
    4, 37, 70, 103, 100, 5, 38, 71, 68, 101, 6, 39, 36, 69, 102, 7,
    8, 41, 74, 107, 104, 9, 42, 75, 72, 105, 10, 43, 40, 73, 106, 11,
    12, 45, 78, 111, 108, 13, 46, 79, 76, 109, 14, 47, 44, 77, 110, 15,
    16, 49, 82, 115, 112, 17, 50, 83, 80, 113, 18, 51, 48, 81, 114, 19,
    20, 53, 86, 119, 116, 21, 54, 87, 84, 117, 22, 55, 52, 85, 118, 23,
    24, 57, 90, 123, 120, 25, 58, 91, 88, 121, 26, 59, 56, 89, 122, 27,
    28, 61, 94, 127, 124, 29, 62, 95, 92, 125, 30, 63, 60, 93, 126, 31,
)
TAPS_GIFT = (8, 13, 19, 35, 67, 106)

# Description B: the table of Peng, Liu and Sun, bit j of nibble i at index 4i + (3 - j)
PERM_SUN = (
    96, 65, 34, 3, 64, 33, 2, 99, 32, 1, 98, 67, 0, 97, 66, 35,
    100, 69, 38, 7, 68, 37, 6, 103, 36, 5, 102, 71, 4, 101, 70, 39,
    104, 73, 42, 11, 72, 41, 10, 107, 40, 9, 106, 75, 8, 105, 74, 43,
    108, 77, 46, 15, 76, 45, 14, 111, 44, 13, 110, 79, 12, 109, 78, 47,
    112, 81, 50, 19, 80, 49, 18, 115, 48, 17, 114, 83, 16, 113, 82, 51,
    116, 85, 54, 23, 84, 53, 22, 119, 52, 21, 118, 87, 20, 117, 86, 55,
    120, 89, 58, 27, 88, 57, 26, 123, 56, 25, 122, 91, 24, 121, 90, 59,
    124, 93, 62, 31, 92, 61, 30, 127, 60, 29, 126, 95, 28, 125, 94, 63,
)
TAPS_SUN = (11, 14, 16, 32, 64, 105)

DESCRIPTIONS = {
    'A (GIFT-128 table, LSB first)': (PERM_GIFT, TAPS_GIFT, False),
    'B (Peng-Liu-Sun table, MSB first)': (PERM_SUN, TAPS_SUN, True),
}

TEST_VECTORS = (
    ('00000000000000000000000000000000', '00000000000000000000000000000000', 'c002be5e64c78a72ab9a3439518352aa'),
    ('00000000000000000000000000000000', '00000000000000000000000000000007', '1ba3363734c09a29f67c23bbb2cccc05'),
    ('00000000000000000000000000000000', '70000000000000000000000000000000', '6f7d7746eaf0d97a154079f6bd846438'),
    ('00000000000000000000000000000000', '44444444444444444444444444444444', '7ad3303667b2af6deef434dd110d7fb8'),
    ('ffffffffffffffffffffffffffffffff', '11111111111111111111111111111111', '806f0cf45b94f0370206975fe78ac10f'),
    ('76543210032032032032032032032032', '789a789a789a789a789a789a789a789a', 'f568e4e628f723ee6d5fbacccf811523'),
    ('23023023023023023023023001234567', 'b6e4789ab6e4789ab6e4789ab6e4789a', '77acdeed645e49da25591bf5f32658a2'),
    ('5920effb52bc61e33a98425321e76915', 'e6517531abf63f3d7805e126943a081c', 'ea5e0713249400a86ec61bb6cdffb364'),
    ('d9bb750877be6eebc339a2258c874fc9', '3325cfadce142135242f8e04752614ab', '2b599d496ee6938cec0bae00c4947b7d'),
    ('25798b6c2b24cd83281de76786213b86', '57cf5777053928343047ebe8dbfc374f', '62b9d55d799a3e784583e7377229a623'),
)


def nibbles_to_bits(nibbles: Sequence[int], msb_first: bool) -> List[int]:
    order = (3, 2, 1, 0) if msb_first else (0, 1, 2, 3)
    return [(nib >> j) & 1 for nib in nibbles for j in order]


def bits_to_nibbles(bits: Sequence[int], msb_first: bool) -> List[int]:
    order = (3, 2, 1, 0) if msb_first else (0, 1, 2, 3)
    return [sum(bits[4 * i + k] << j for k, j in enumerate(order)) for i in range(32)]


def key_update(key: Sequence[int]) -> List[int]:
    # One-bit cyclic right rotation of the 128-bit value, taken over eight 16-bit words read least significant bit first
    words = [(key[4 * g] << 12) | (key[4 * g + 1] << 8) | (key[4 * g + 2] << 4) | key[4 * g + 3] for g in range(8)]
    bits = [(w >> s) & 1 for w in words for s in range(16)]
    bits = bits[1:] + bits[:1]
    words = [sum(bits[16 * g + s] << s for s in range(16)) for g in range(8)]
    return [(w >> 12) & 0xF if k == 0 else (w >> (12 - 4 * k)) & 0xF for w in words for k in range(4)]


def encrypt(key: Sequence[int], pt: Sequence[int], perm: Sequence[int], taps: Sequence[int], msb_first: bool) -> List[int]:
    state = [p ^ k for p, k in zip(pt, key)]
    round_key = list(key)
    for r in range(N_ROUNDS):
        state = [SBOX[n] for n in state]
        bits = nibbles_to_bits(state, msb_first)
        permuted = [0] * 128
        for src, dst in enumerate(perm):
            permuted[dst] = bits[src]
        for b, pos in enumerate(taps):
            permuted[pos] ^= (RC[r] >> b) & 1
        state = bits_to_nibbles(permuted, msb_first)
        round_key = key_update(round_key)
        state = [s ^ k for s, k in zip(state, round_key)]
    # The ciphertext is written in reversed nibble order
    return state[::-1]


def hex_to_nibbles(hex_str: str) -> List[int]:
    return [int(c, 16) for c in hex_str]


def nibbles_to_hex(nibbles: Sequence[int]) -> str:
    return ''.join(f"{n:x}" for n in nibbles)


if __name__ == '__main__':
    all_ok = True
    for t, (key_hex, pt_hex, ct_hex) in enumerate(TEST_VECTORS, 1):
        outputs = {}
        for name, (perm, taps, msb_first) in DESCRIPTIONS.items():
            outputs[name] = nibbles_to_hex(encrypt(hex_to_nibbles(key_hex), hex_to_nibbles(pt_hex), perm, taps, msb_first))
        values = set(outputs.values())
        ok = len(values) == 1 and ct_hex in values
        all_ok &= ok
        print(f"Test {t:2d}: {'PASS' if ok else 'FAIL'}  " + '  '.join(f"{name}: {ct}" for name, ct in outputs.items()))
    print("Both descriptions agree with the specification on every vector" if all_ok else "Mismatch found")
