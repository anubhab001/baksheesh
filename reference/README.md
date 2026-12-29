# Reference Implementations

- `baksheesh.py`: GIFT heritage, encryption and decryption.
- `baksheesh_gift.py`: Both forms of the bit permutation.
- `baksheesh_zorro_T4.py`, `baksheesh_zorro_128bitT.py`: ZORRO heritage.
- `baksheesh_gift_4bit.c`, `baksheesh_gift_8bit.c`, `baksheesh_gift.cpp`: C (nibble-wise and byte-wise state) and C++, encryption and decryption.
- `round_constants.py`: Generation of the round constants.
- `testcases.md`: Test cases (key, plaintext, ciphertext).

Each code checks itself against `testcases.md`; C and C++: `gcc -O2 -o bak4 baksheesh_gift_4bit.c && ./bak4`, `gcc -O2 -o bak8 baksheesh_gift_8bit.c && ./bak8`, `g++ -O2 -o bakcpp baksheesh_gift.cpp && ./bakcpp`.


## Round-by-Round Encryption Walkthrough

* Plaintext : `57cf5777053928343047ebe8dbfc374f`
* Key       : `25798b6c2b24cd83281de76786213b86`
* Ciphertext: `4555be58a9bc4fafbc2b8fb3b88886a0`


| Round | Round key | Updated state (at round end) |
|:-:|:-:|:-:|
| 00 | `25798b6c2b24cd83281de76786213b86` | `72b6dc1b2e1de5b7185a0c8f5ddd0cc9` |
| 01 | `12bcc5b6159266c1940ef3b3c3109dc3` | `f250555e37a56c47962d36042f56e8e6` |
| 02 | `895e62db0ac93360ca0779d9e1884ee1` | `bc27ab060f051352bd958294b456e4e7` |
| 03 | `c4af316d856499b06503bcecf0c42770` | `4fbe0ed2e511718f041d7a239af01872` |
| 04 | `625798b6c2b24cd83281de76786213b8` | `601334e6bd887be4019562c0ce2b192e` |
| 05 | `312bcc5b6159266c1940ef3b3c3109dc` | `9e84da3930bbc6791486b955a63234bb` |
| 06 | `1895e62db0ac93360ca0779d9e1884ee` | `f1f9453b0fb004ff729ebb6647bba064` |
| 07 | `0c4af316d856499b06503bcecf0c4277` | `9d498d3c9365a3b231695b75d33db29e` |
| 08 | `8625798b6c2b24cd83281de76786213b` | `7165bb1880dee87b3fb32801df50b3fc` |
| 09 | `c312bcc5b6159266c1940ef3b3c3109d` | `897679d450cfc059c1bb169323758609` |
| 10 | `e1895e62db0ac93360ca0779d9e1884e` | `0fe6172f401fc5c7aa9c2bbb36f8aa35` |
| 11 | `70c4af316d856499b06503bcecf0c427` | `e2e8bde05db0b6d4ec73d121cb6c46ae` |
| 12 | `b8625798b6c2b24cd83281de76786213` | `4b0a93f9d4c8508a8688d5d5154b391a` |
| 13 | `dc312bcc5b6159266c1940ef3b3c3109` | `619fefd27c1896bf77dc80ce86bdbe64` |
| 14 | `ee1895e62db0ac93360ca0779d9e1884` | `fadcf72ca2d24990750526dd2f5df021` |
| 15 | `770c4af316d856499b06503bcecf0c42` | `752f1221c2132c7006395a56e828de40` |
| 16 | `3b8625798b6c2b24cd83281de7678621` | `7962b8babb26ca478985d5c71138b74e` |
| 17 | `9dc312bcc5b6159266c1940ef3b3c310` | `f56e7a2f379bc25cce8b524c34993f17` |
| 18 | `4ee1895e62db0ac93360ca0779d9e188` | `4a96eea2b15f961c0f94abf422358630` |
| 19 | `2770c4af316d856499b06503bcecf0c4` | `b0645bda8e4b358c4af9164d18f4e99d` |
| 20 | `13b8625798b6c2b24cd83281de767862` | `bdccffc8202bbab16dfd882ecd9aeb34` |
| 21 | `09dc312bcc5b6159266c1940ef3b3c31` | `21bc85d4a96865dbe304b78fef19b300` |
| 22 | `84ee1895e62db0ac93360ca0779d9e18` | `c84ece548ff48adf91a4b092585bea0f` |
| 23 | `42770c4af316d856499b06503bcecf0c` | `1da3db1f320f775defb330a94e5d7d4f` |
| 24 | `213b8625798b6c2b24cd83281de76786` | `93444d92bb891119a4d39058041b7f4d` |
| 25 | `109dc312bcc5b6159266c1940ef3b3c3` | `c3356c3f022161262d04542ef4ea0bc9` |
| 26 | `884ee1895e62db0ac93360ca0779d9e1` | `d96613338642fe1c0d67cf155a1bcbd0` |
| 27 | `c42770c4af316d856499b06503bcecf0` | `6d75d48212f48895e83800d7c610cdf3` |
| 28 | `6213b8625798b6c2b24cd83281de7678` | `40a6662d989459c67c600b9239811569` |
| 29 | `3109dc312bcc5b6159266c1940ef3b3c` | `89d79f599b6df5f447db4bcbca13e9f9` |
| 30 | `1884ee1895e62db0ac93360ca0779d9e` | `f56dccd742478fe70ba0818f49f2548b` |
| 31 | `0c42770c4af316d856499b06503bcecf` | `80ff433ad616bea1647fafb916d9d70f` |
| 32 | `86213b8625798b6c2b24cd83281de767` | `ffa213053e521eae26a40e2bb5997d58` |
| 33 | `c3109dc312bcc5b6159266c1940ef3b3` | `d2634b5cc7e166402de0c1ad93cbe5cb` |
| 34 | `e1884ee1895e62db0ac93360ca0779d9` | `42f933a56f564ae00f03d197126c481d` |
| 35 | `f0c42770c4af316d856499b06503bcec` | `4555be58a9bc4fafbc2b8fb3b88886a0` |

