# Baksheesh #
Source codes of Baksheesh ([IACR ePrint](https://eprint.iacr.org/2023/750), [CiC](https://cic.iacr.org/p/2/4/31)), a lightweight block cipher.

## Notes ##
1. The GIFT heritage ([baksheesh.py](reference/baksheesh.py)) and the ZORRO heritage ([baksheesh_zorro_T4.py](reference/baksheesh_zorro_T4.py), [baksheesh_zorro_128bitT.py](reference/baksheesh_zorro_128bitT.py)) generate identical test cases.
2. Every implementation checks itself against the test cases ([testcases.md](reference/testcases.md)), written with the most significant nibble first. The test cases of the CiC version do not match, due to a bug in the key schedule.
3. The bit permutation is the GIFT-128 one with the bits of each nibble reversed, as advised in the [code](https://github.com/SunLing134340/Supplementary_Material_BAKSHEESH/blob/main/main.cpp) of Peng et al. ([IACR ePrint](https://eprint.iacr.org/2024/1801), [ICISC](https://doi.org/10.1007/978-981-96-5566-3_2)). The fixsliced codes reverse the bit order of the S-box instead, so the GIFT-128 fixslicing applies directly.
4. We thank Yong Liu (University of Chinese Academy of Sciences) for valuable feedback on the specification, in particular on the key schedule of the earlier codes.

## Power Traces (Unprotected S-box) ##
* [Hardware](https://vutbr-my.sharepoint.com/:f:/g/personal/xgerli02_vutbr_cz/Enz_sj83kBZCoWbzeIeYAukBIfBt8SbwJYZCy9PCNPhEbg?e=Re2p1T)
* [Software](https://vutbr-my.sharepoint.com/:f:/g/personal/xgerli02_vutbr_cz/EpmiMzJtXM5Et_w_spJZM2gBnP_LieJ7sVeTOFugsPr7Mg?e=nJm5g3)
