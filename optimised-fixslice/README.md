# Fix-slice Implementation (GIFT Heritage)

- `baksheesh_gift_fixslice.h`, `baksheesh_gift_fixslice.c`: Fix-slice encryption and key schedule (GIFT-128 bit permutation).
- `correctness_test.c`: Known-answer tests of the specification.
- `comprehensive_benchmark.c`: Throughput benchmark.

```
make test       # known-answer tests
make benchmark  # throughput
```
