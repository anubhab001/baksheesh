
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROUND 35
#define MAX_CASES 16

//SBox
const unsigned char SBox[16] = {3, 0, 6, 13, 11, 5, 8, 14, 12, 15, 9, 2, 4, 10, 7, 1};
const unsigned char InvSBox[16] = {1, 15, 11, 0, 12, 5, 2, 14, 6, 10, 13, 4, 8, 3, 7, 9};

//Bit permutation
const unsigned char PermBits[128] = {0, 33, 66, 99, 96, 1, 34, 67, 64, 97, 2, 35, 32, 65, 98, 3, 4, 37, 70, 103, 100, 5, 38, 71, 68, 101, 6, 39, 36, 69, 102, 7, 8, 41, 74, 107, 104, 9, 42, 75, 72, 105, 10, 43, 40, 73, 106, 11, 12, 45, 78, 111, 108, 13, 46, 79, 76, 109, 14, 47, 44, 77, 110, 15, 16, 49, 82, 115, 112, 17, 50, 83, 80, 113, 18, 51, 48, 81, 114, 19, 20, 53, 86, 119, 116, 21, 54, 87, 84, 117, 22, 55, 52, 85, 118, 23, 24, 57, 90, 123, 120, 25, 58, 91, 88, 121, 26, 59, 56, 89, 122, 27, 28, 61, 94, 127, 124, 29, 62, 95, 92, 125, 30, 63, 60, 93, 126, 31};
const unsigned char PermBitsInv[128] = {0, 5, 10, 15, 16, 21, 26, 31, 32, 37, 42, 47, 48, 53, 58, 63, 64, 69, 74, 79, 80, 85, 90, 95, 96, 101, 106, 111, 112, 117, 122, 127, 12, 1, 6, 11, 28, 17, 22, 27, 44, 33, 38, 43, 60, 49, 54, 59, 76, 65, 70, 75, 92, 81, 86, 91, 108, 97, 102, 107, 124, 113, 118, 123, 8, 13, 2, 7, 24, 29, 18, 23, 40, 45, 34, 39, 56, 61, 50, 55, 72, 77, 66, 71, 88, 93, 82, 87, 104, 109, 98, 103, 120, 125, 114, 119, 4, 9, 14, 3, 20, 25, 30, 19, 36, 41, 46, 35, 52, 57, 62, 51, 68, 73, 78, 67, 84, 89, 94, 83, 100, 105, 110, 99, 116, 121, 126, 115};

//Round constants
const unsigned char RC[ROUND] = {2, 33, 16, 9, 36, 19, 40, 53, 26, 13, 38, 51, 56, 61, 62, 31, 14, 7, 34, 49, 24, 45, 54, 59, 28, 47, 22, 43, 20, 11, 4, 3, 32, 17, 8};
//Tap positions for round constants
const unsigned char TP[6] = {8, 13, 19, 35, 67, 106};

void Baksheesh_enc(unsigned char *state, unsigned char *key);
void Key_update(unsigned char *key);
void Baksheesh_dec(unsigned char *state, unsigned char *key);
void Key_update_dec(unsigned char *key);

//To check the internal values
void Display_state_nibble(unsigned char *state);
void Display_state_bit(unsigned char *state);
/***************************************************************************************************************************************************************************************************************************************************/
/***************************************************************************************************************************************************************************************************************************************************/

//Convert a 32-character hex string into a nibble array (state[0] is the least significant nibble, i.e. the rightmost character)
void Hex_to_nibble(const char *hex, unsigned char *out){
  for(int i = 0; i < 32; i++){
    char c = hex[i];
    out[31 - i] = (c <= '9') ? (c - '0') : ((c | 0x20) - 'a' + 10);
  }
}

//Read the test cases (key, plaintext, ciphertext) from a file
static int Load_cases(const char *path, char kat[][3][33], int max){
  FILE *f = fopen(path, "r");
  char line[256];
  int n = 0;
  if(!f){ return 0; }
  while(n < max && fgets(line, sizeof(line), f)){
    if(line[0] == '#'){ continue; }
    if(sscanf(line, "| %*d | %32s | %32s | %32s |", kat[n][0], kat[n][1], kat[n][2]) == 3){ n++; }
  }
  fclose(f);
  return n;
}

int main(int argc, char **argv){

  //Test cases from testcases.md (or the file given as argument)
  static char kat[MAX_CASES][3][33];
  int n = Load_cases((argc > 1) ? argv[1] : "testcases.md", kat, MAX_CASES);
  if(n == 0){ printf("No test cases found\n"); return 1; }
  int pass = 0;

  for(int t = 0; t < n; t++){
    unsigned char K[32], P[32], C[32], key[32], state[32];
    Hex_to_nibble(kat[t][0], K);
    Hex_to_nibble(kat[t][1], P);
    Hex_to_nibble(kat[t][2], C);

    for(int i = 0; i < 32; i++){ state[i] = P[i]; key[i] = K[i]; }
    Baksheesh_enc(state, key);
    int enc_ok = 1;
    for(int i = 0; i < 32; i++){ if(state[i] != C[i]) enc_ok = 0; }

    printf("Test %d (encryption %s)\n", t + 1, enc_ok ? "PASS" : "FAIL");
    printf("Key       : "); Display_state_nibble(K);
    printf("Plaintext : "); Display_state_nibble(P);
    printf("Ciphertext: "); Display_state_nibble(state);

    for(int i = 0; i < 32; i++){ key[i] = K[i]; }
    Baksheesh_dec(state, key);
    int dec_ok = 1;
    for(int i = 0; i < 32; i++){ if(state[i] != P[i]) dec_ok = 0; }
    printf("Decryption: %s\n\n", dec_ok ? "PASS" : "FAIL");

    if(enc_ok && dec_ok){ pass++; }
  }

  printf("Result: %d/%d passed\n", pass, n);

  return (pass == n) ? 0 : 1;
}

/***************************************************************************************************************************************************************************************************************************************************/
/***************************************************************************************************************************************************************************************************************************************************/

void Baksheesh_enc(unsigned char *state, unsigned char *key){

  //Whitening key
  for(int i = 0; i < 32; i++){
    state[i] ^= key[i];
  }

  //Round function
  for(int r = 0; r < ROUND; r++){

    //SubCells
    for(int i = 0; i < 32; i++){
      state[i] = SBox[state[i]];
    }

    //PermBits
    //Convert nibble-wise variables into bit-wise variables
    unsigned char tmp[128];
    unsigned char buf[128];
    for(int i = 0; i < 32; i++){
      for(int j = 0; j < 4; j++){
        tmp[(i * 4) + j] = (state[i] >> j) & 0x1;
      }
    }
    //Bit permutation
    for(int i = 0; i < 128; i++){
      buf[PermBits[i]] = tmp[i];
    }

    //AddConstants
    buf[TP[0]] ^= RC[r] & 0x1;
    buf[TP[1]] ^= (RC[r] >> 1) & 0x1;
    buf[TP[2]] ^= (RC[r] >> 2) & 0x1;
    buf[TP[3]] ^= (RC[r] >> 3) & 0x1;
    buf[TP[4]] ^= (RC[r] >> 4) & 0x1;
    buf[TP[5]] ^= (RC[r] >> 5) & 0x1;

    //Convert bit-wise variables into nibble-wise variables
    for(int i = 0; i < 32; i++){
      state[i] = buf[(4 * i)] ^ (buf[(4 * i) + 1] << 1) ^ (buf[(4 * i) + 2] << 2) ^ (buf[(4 * i) + 3] << 3);
    }

    //KeyUpdate
    Key_update(key);

    //AddRoundKey
    for(int i = 0; i < 32; i++){
      state[i] ^= key[i];
    }

  }

}

void Baksheesh_dec(unsigned char *state, unsigned char *key){

  //Set key
  for(int i = 0; i < ROUND; i++){
    Key_update(key);
  }

  //Round function
  for(int r = 0; r < ROUND; r++){


    //AddRoundKey
    for(int i = 0; i < 32; i++){
      state[i] ^= key[i];
    }

    Key_update_dec(key);

    //PermBits
    //Convert nibble-wise variables into bit-wise variables
    unsigned char tmp[128];
    unsigned char buf[128];
    for(int i = 0; i < 32; i++){
      for(int j = 0; j < 4; j++){
        tmp[(i * 4) + j] = (state[i] >> j) & 0x1;
      }
    }
    //AddConstants
    tmp[TP[0]] ^= RC[ROUND - 1 - r] & 0x1;
    tmp[TP[1]] ^= (RC[ROUND - 1 - r] >> 1) & 0x1;
    tmp[TP[2]] ^= (RC[ROUND - 1 - r] >> 2) & 0x1;
    tmp[TP[3]] ^= (RC[ROUND - 1 - r] >> 3) & 0x1;
    tmp[TP[4]] ^= (RC[ROUND - 1 - r] >> 4) & 0x1;
    tmp[TP[5]] ^= (RC[ROUND - 1 - r] >> 5) & 0x1;

    //Bit permutation
    for(int i = 0; i < 128; i++){
      buf[PermBitsInv[i]] = tmp[i];
    }
    //Convert bit-wise variables into nibble-wise variables
    for(int i = 0; i < 32; i++){
      state[i] = buf[(4 * i)] ^ (buf[(4 * i) + 1] << 1) ^ (buf[(4 * i) + 2] << 2) ^ (buf[(4 * i) + 3] << 3);
    }

    //SubCells
    for(int i = 0; i < 32; i++){
      state[i] = InvSBox[state[i]];
    }


  }


  //Whitening key
  for(int i = 0; i < 32; i++){
    state[i] ^= key[i];
  }

}

void Key_update(unsigned char *key){

  //One-bit cyclic right rotation of the 128-bit key
  unsigned char low = key[0] & 0x1;
  for(int i = 0; i < 31; i++){
    key[i] = (key[i] >> 1) | ((key[i + 1] & 0x1) << 3);
  }
  key[31] = (key[31] >> 1) | (low << 3);

}

void Key_update_dec(unsigned char *key){

  //One-bit cyclic left rotation (inverse of the encryption key update)
  unsigned char high = (key[31] >> 3) & 0x1;
  for(int i = 31; i > 0; i--){
    key[i] = ((key[i] << 1) & 0xF) | ((key[i - 1] >> 3) & 0x1);
  }
  key[0] = ((key[0] << 1) & 0xF) | high;

}

/***************************************************************************************************************************************************************************************************************************************************/
/***************************************************************************************************************************************************************************************************************************************************/


void Display_state_nibble(unsigned char *state){

  for(int i = 31; i >= 0; i--){
    printf("%x", state[i]);
  }
  printf("\n");

}

void Display_state_bit(unsigned char *state){

  printf(" ");
  for(int i = 31; i >= 0; i--){
    for(int j = 3; j >= 0; j--){
      printf("%x", ((state[i] >> j) & 0x1));
    }
    printf(" ");
  }
  printf("\n");
}