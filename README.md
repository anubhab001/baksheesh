# Baksheesh #
This [repository](https://github.com/anubhab001/baksheesh) contains source-codes related to Baksheesh ([IACR ePrint](https://eprint.iacr.org/2023/750), [CiC](https://cic.iacr.org/p/2/4/31)), a lightweight block cipher.


## Directory Structure ##

```
.
├── hardware-ti-order-3
├── hardware-unprotected
├── optimised-fixslice
├── optimised-software-fixslice
└── reference
```

## Notes ##
1. The GIFT heritage ([baksheesh.py](reference/baksheesh.py)) and the ZORRO heritage ([baksheesh_zorro_T4.py](reference/baksheesh_zorro_T4.py), [baksheesh_zorro_128bitT.py](reference/baksheesh_zorro_128bitT.py)) generate identical test cases.
2. In the test cases the plaintext and the key are read left-to-right and the ciphertext right-to-left; the left-to-right ciphertext is equally valid, as shown in the [round-by-round example](reference/README.md).
3. The bit permutation is the GIFT-128 one with the bits of each nibble reversed, following the advice in [Sun et al.'s code](https://github.com/SunLing134340/Supplementary_Material_BAKSHEESH/blob/main/main.cpp); [baksheesh_gift.py](reference/baksheesh_gift.py) runs both forms. The fix-slice codes use the GIFT-128 bit permutation for simplicity.

## Acknowledgment ##
We thank Yong Liu (University of Chinese Academy of Sciences, Beijing, PR China) for taking interest in our cipher and providing valuable feedback on the specification.

## External Links ##
* Traces (power) for unprotected SBox:
    * [Hardware](
    https://vutbr-my.sharepoint.com/:f:/g/personal/xgerli02_vutbr_cz/Enz_sj83kBZCoWbzeIeYAukBIfBt8SbwJYZCy9PCNPhEbg?e=Re2p1T)
    * [Software](https://vutbr-my.sharepoint.com/:f:/g/personal/xgerli02_vutbr_cz/EpmiMzJtXM5Et_w_spJZM2gBnP_LieJ7sVeTOFugsPr7Mg?e=nJm5g3)
