/* Host check of the C code on ../reference/testcases.md (one table row per test case). */
#include <stdio.h>
#include <string.h>
#include "baksheesh.h"

static int hex(u8 *out, const char *s) {
	for (int i = 0; i < 16; i++) {
		unsigned v;
		if (sscanf(s + 2 * i, "%2x", &v) != 1) return 0;
		out[i] = (u8)v;
	}
	return 1;
}

int main(int argc, char **argv) {
	FILE *f = fopen(argc > 1 ? argv[1] : "../reference/testcases.md", "r");
	char line[256], k[64], p[64], c[64];
	int n = 0, ok = 0;
	if (!f) { perror("testcases.md"); return 2; }
	while (fgets(line, sizeof line, f)) {
		u8 key[16], pt[16], ct[16], out[16];
		u32 rk[BAKSHEESH_RK_WORDS];
		if (line[0] == '#' || sscanf(line, "| %*d | %32s | %32s | %32s |", k, p, c) != 3) continue;
		if (!hex(key, k) || !hex(pt, p) || !hex(ct, c)) continue;
		baksheesh_keyschedule(rk, key);
		baksheesh_c_encrypt_block(out, rk, pt);
		n++;
		ok += memcmp(out, ct, 16) == 0;
	}
	fclose(f);
	printf("BAKSHEESH fixsliced C: %d/%d test cases pass\n", ok, n);
	return !(n > 0 && ok == n);
}
