# Fix-slice Implementation (GIFT Heritage)

- `baksheesh_gift_fixslice.h`, `baksheesh_gift_fixslice.c`: Fix-slice encryption and key schedule (GIFT-128 bit permutation).
- `correctness_test.c`: Known-answer tests of the specification.
- `comprehensive_benchmark.c`: Throughput benchmark.
- `baksheesh_3bit_sbox_analysis.sage`: Properties of the 3-bit SBox of the ZORRO heritage.

```
make test       # known-answer tests
make benchmark  # throughput
```
