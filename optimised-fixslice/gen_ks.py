#!/usr/bin/env python3
"""Writes baksheesh_ks.h, the key schedule of the fixsliced BAKSHEESH code.

Round key j is the key rotated right by j bits. Each fixsliced round-key word is a bit
permutation of an earlier one, written as rotate-and-mask terms; the round constants and
the constant S[0] of the SBox are folded in. A Python model of the fixsliced code is
checked on ../reference/testcases.md first.  Run: python3 gen_ks.py
"""
import os

M = 0xffffffff
ROUNDS = 35
SBOX = [int(c, 16) for c in "306DB58ECF924A71"]
RC = (2, 33, 16, 9, 36, 19, 40, 53, 26, 13, 38, 51, 56, 61, 62, 31, 14, 7, 34,
      49, 24, 45, 54, 59, 28, 47, 22, 43, 20, 11, 4, 3, 32, 17, 8)
TAPS = (8, 13, 19, 35, 67, 106)  # bit positions in b_127 ... b_0
HERE = os.path.dirname(os.path.abspath(__file__))


def PG(i):  # GIFT-128 bit permutation: bit i moves to PG(i)
    return 4 * (i // 16) + 32 * ((3 * ((i % 16) // 4) + (i % 4)) % 4) + (i % 4)


def reference(x, k):
    """BAKSHEESH on the integers b_127 ... b_0 and k_127 ... k_0"""
    x ^= k
    for r in range(ROUNDS):
        x = sum(SBOX[(x >> (4 * j)) & 15] << (4 * j) for j in range(32))
        x = sum(((x >> i) & 1) << PG(i) for i in range(128))
        for i, t in enumerate(TAPS):
            x ^= ((RC[r] >> i) & 1) << t
        k = (k >> 1) | ((k & 1) << 127)
        x ^= k
    return x


# ------------------------------------------------------------ fixsliced model
def ror(x, n):
    return ((x >> n) | (x << (32 - n))) & M if n else x


def swm(x, mask, n):
    t = (x ^ (x >> n)) & mask
    x ^= t
    return (x ^ (t << n)) & M


def nib(x, m0, n0, m1, n1):
    return (((x >> n0) & m0) | ((x & m1) << n1)) & M


def pack(inp):
    s = [(inp[6] << 24) | (inp[7] << 16) | (inp[14] << 8) | inp[15],
         (inp[4] << 24) | (inp[5] << 16) | (inp[12] << 8) | inp[13],
         (inp[2] << 24) | (inp[3] << 16) | (inp[10] << 8) | inp[11],
         (inp[0] << 24) | (inp[1] << 16) | (inp[8] << 8) | inp[9]]
    for i in range(4):
        s[i] = swm(s[i], 0x0a0a0a0a, 3)
        s[i] = swm(s[i], 0x00cc00cc, 6)

    def sm2(a, b, mask, n):
        t = (s[b] ^ (s[a] >> n)) & mask
        s[b] ^= t
        s[a] = (s[a] ^ (t << n)) & M
    sm2(0, 1, 0x000f000f, 4); sm2(0, 2, 0x000f000f, 8); sm2(0, 3, 0x000f000f, 12)
    sm2(1, 2, 0x00f000f0, 4); sm2(1, 3, 0x00f000f0, 8); sm2(2, 3, 0x0f000f00, 4)
    return s


def lin(c, s):
    s = s[:]
    if c == 0:
        s[3] = nib(s[3], 0x77777777, 1, 0x11111111, 3)
        s[1] = nib(s[1], 0x33333333, 2, 0x33333333, 2)
        s[2] = nib(s[2], 0x11111111, 3, 0x77777777, 1)
    elif c == 1:
        s[0] = nib(s[0], 0x0fff0fff, 4, 0x000f000f, 12)
        s[1] = nib(s[1], 0x00ff00ff, 8, 0x00ff00ff, 8)
        s[2] = nib(s[2], 0x000f000f, 12, 0x0fff0fff, 4)
    elif c == 2:
        s[3] = ror(s[3], 16); s[2] = ror(s[2], 16)
        s[1] = swm(s[1], 0x55555555, 1)
        s[2] = swm(s[2], 0x00005555, 1)
        s[3] = swm(s[3], 0x55550000, 1)
    elif c == 3:
        s[0] = nib(s[0], 0x03030303, 6, 0x3f3f3f3f, 2)
        s[1] = nib(s[1], 0x0f0f0f0f, 4, 0x0f0f0f0f, 4)
        s[2] = nib(s[2], 0x3f3f3f3f, 2, 0x03030303, 6)
    else:
        s[3] = ror(s[3], 24); s[1] = ror(s[1], 16); s[2] = ror(s[2], 8)
        s[0], s[3] = s[3], s[0]
    return s


CONV = [3, 1, 2, 0]                   # SBox output y_b goes to argument slot CONV[b]
ORDER = ([0, 1, 2, 3], [3, 1, 2, 0])  # SBox argument order, even/odd round


def sbox_slices(s, c, f):
    o = ORDER[c % 2]
    y = f([s[o[i]] for i in range(4)])
    out = s[:]
    for b in range(4):
        out[o[CONV[b]]] = y[b]
    return out


def table_slices(S):
    def f(x):
        y = [0] * 4
        for j in range(32):
            v = sum(((x[i] >> j) & 1) << i for i in range(4))
            for b in range(4):
                y[b] |= ((S[v] >> b) & 1) << j
        return y
    return f


def to_bytes(x):
    return list(x.to_bytes(16, "big"))


def where(s):
    hits = [(w, b) for w in range(4) for b in range(32) if s[w] >> b & 1]
    assert len(hits) == 1
    return hits[0]


# Fr[(r, b)]: fixsliced position of bit b of the packed input after r rounds without SBox
Fr = {}
for b in range(128):
    s = pack(to_bytes(1 << b))
    Fr[(0, b)] = where(s)
    for r in range(1, 6):
        s = lin((r - 1) % 5, sbox_slices(s, (r - 1) % 5, lambda x: x))
        Fr[(r, b)] = where(s)
PGinv = {PG(i): i for i in range(128)}


def pos(r, y):
    """fixsliced (word, bit) of bit y of the round-r key (r >= 1)"""
    rr = (r - 1) % 5 + 1
    for _ in range(rr):
        y = PGinv[y]
    return Fr[(rr, y)]


def rk_words(r, k):
    """fixsliced round-key words of round r (1-based), with the round constant and S[0]"""
    out = [0] * 4
    for y in range(128):
        bit = (k >> ((y + r) % 128)) & 1
        if y in TAPS:
            bit ^= (RC[r - 1] >> TAPS.index(y)) & 1
        if bit:
            W, B = pos(r, y)
            out[W] ^= 1 << B
    for i in range(4):
        if SBOX[0] >> i & 1:
            out[pos(r, i)[0]] ^= M
    return out


def model(x, k):
    f = table_slices([v ^ SBOX[0] for v in SBOX])
    s = [a ^ b for a, b in zip(pack(to_bytes(x)), pack(to_bytes(k)))]
    for r in range(1, ROUNDS + 1):
        c = (r - 1) % 5
        s = [a ^ b for a, b in zip(lin(c, sbox_slices(s, c, f)), rk_words(r, k))]
    return sum(1 << b for b in range(128) if s[Fr[(0, b)][0]] >> Fr[(0, b)][1] & 1)


# ------------------------------------------------------------ C code
def groups(pairs):
    """list of (source bit, destination bit) -> {rotation: mask}"""
    g = {}
    for a, b in pairs:
        d = (a - b) % 32
        g[d] = g.get(d, 0) | (1 << a)
    return g


def wordbits(r):
    """per round-key word: the 32 key-bit indices it holds (r = 0: whitening key)"""
    out = [[None] * 32 for _ in range(4)]
    for y in range(128):
        W, B = Fr[(0, y)] if r == 0 else pos(r, y)
        out[W][B] = (y + r) % 128
    return out


def emit_ks():
    L = ["/* generated by gen_ks.py -- do not edit */",
         f"/* BAKSHEESH: {ROUNDS} rounds */",
         "void baksheesh_keyschedule(u32 *rk, const u8 *key) {",
         "\tu32 p[4];", "\tpacking(p, key);"]
    L += [f"\trk[{w}] = p[{w}];" for w in range(4)]
    words = [(0, W, bits) for W, bits in enumerate(wordbits(0))]
    imms, total = {(0, W): 0 for W in range(4)}, 0
    for r in range(1, ROUNDS + 1):
        imm = rk_words(r, 0)
        for W, tgt in enumerate(wordbits(r)):
            best = None
            for (rr, WW, srcb) in words:
                if set(srcb) != set(tgt):
                    continue
                at = {b: i for i, b in enumerate(srcb)}
                g = groups([(at[b], i) for i, b in enumerate(tgt)])
                if best is None or len(g) < len(best[0]):
                    best = (g, rr, WW)
            g, rr, WW = best
            total += len(g)
            c, terms = imm[W], []
            for d, mask in sorted(g.items()):
                c ^= ror(imms[(rr, WW)] & mask, d)
                e = f"rk[{4 * rr + WW}]"
                e = e if mask == M else f"({e} & 0x{mask:08x}u)"
                terms.append(e if d == 0 else f"ROR32({e}, {d})")
            e = " | ".join(terms)
            L.append(f"\trk[{4 * r + W}] = " + (f"({e}) ^ 0x{c:08x}u;" if c else f"{e};"))
            words.append((r, W, tgt)); imms[(r, W)] = imm[W]
    L.append("}")
    return "\n".join(L) + "\n", total


if __name__ == "__main__":
    path = os.path.join(HERE, "..", "reference", "testcases.md")
    rows = [[c.strip() for c in l.split("|")[2:5]] for l in open(path) if l.startswith("|")]
    cases = [[int(v, 16) for v in r] for r in rows if len(r) == 3 and all(len(v) == 32 for v in r)]
    for k, p, c in cases:
        assert reference(p, k) == c and model(p, k) == c
    print(f"reference and fixsliced model: {len(cases)} test cases pass")
    code, total = emit_ks()
    open(os.path.join(HERE, "baksheesh_ks.h"), "w").write(code)
    print(f"wrote baksheesh_ks.h ({total} rotate-and-mask terms)")
