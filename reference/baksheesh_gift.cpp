/*
BAKSHEESH-GIFT: Reference implementation with 4-bit SBox
*/

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace std;

int Sbox[16] = {0x3, 0x0, 0x6, 0xD, 0xB, 0x5, 0x8, 0xE, 0xC, 0xF, 0x9, 0x2, 0x4, 0xA, 0x7, 0x1};
int SboxInv[16] = {0x1, 0xF, 0xB, 0x0, 0xC, 0x5, 0x2, 0xE, 0x6, 0xA, 0xD, 0x4, 0x8, 0x3, 0x7, 0x9};

int RoundConstant[35] = {2, 33, 16, 9, 36, 19, 40, 53, 26, 13, 38, 51, 56, 61, 62, 31, 14, 7, 34, 49, 24, 45, 54, 59, 28, 47, 22, 43, 20, 11, 4, 3, 32, 17, 8};

int BitPermutation[128] = {96, 65, 34, 3, 64, 33, 2, 99, 32, 1, 98, 67, 0, 97, 66, 35, 100, 69, 38, 7, 68, 37, 6, 103, 36, 5, 102, 71, 4, 101, 70, 39, 104, 73, 42, 11, 72, 41, 10, 107, 40, 9, 106, 75, 8, 105, 74, 43, 108, 77, 46, 15, 76, 45, 14, 111, 44, 13, 110, 79, 12, 109, 78, 47, 112, 81, 50, 19, 80, 49, 18, 115, 48, 17, 114, 83, 16, 113, 82, 51, 116, 85, 54, 23, 84, 53, 22, 119, 52, 21, 118, 87, 20, 117, 86, 55, 120, 89, 58, 27, 88, 57, 26, 123, 56, 25, 122, 91, 24, 121, 90, 59, 124, 93, 62, 31, 92, 61, 30, 127, 60, 29, 126, 95, 28, 125, 94, 63};

void KeySchedule(int Key[8], int SubKey[36][8])
{
    for (int group = 0; group < 8; group++)
    {
        SubKey[0][group] = Key[group];
    }
    for (int round = 1; round < 36; round++)
    {
        // Nibbles of the previous round key, least significant first
        int nib[32];
        for (int word = 0; word < 8; word++)
        {
            for (int n = 0; n < 4; n++)
            {
                nib[4 * word + n] = (SubKey[round - 1][word] >> (4 * (3 - n))) & 0xf;
            }
        }

        // One-bit cyclic right rotation of the 128-bit key
        int rot[32];
        for (int i = 0; i < 32; i++)
        {
            rot[i] = (nib[i] >> 1) | ((nib[(i + 1) % 32] & 1) << 3);
        }

        for (int word = 0; word < 8; word++)
        {
            SubKey[round][word] = 0;
            for (int n = 0; n < 4; n++)
            {
                SubKey[round][word] |= (rot[4 * word + n] << (4 * (3 - n)));
            }
        }
    }
}

void BAKSHEESH_Enc(int Plaintext[8], int SubKey[36][8], int Ciphertext[8])
{
    int X[8];
    for (int group = 0; group < 8; group++)
    {
        X[group] = Plaintext[group];
    }
    for (int round = 0; round < 35; round++)
    {
        for (int group = 0; group < 8; group++)
        {
            X[group] ^= SubKey[round][group];
        }
        int Y[32];
        for (int group = 0; group < 8; group++)
        {
            for (int sbox = 0; sbox < 4; sbox++)
            {
                Y[4 * group + sbox] = Sbox[(X[group] >> (4 * (3 - sbox))) & (0xf)];
            }
        }
        
        int InState[128];
        for (int sbox = 0; sbox < 32; sbox++)
        {
            for (int bit = 0; bit < 4; bit++)
            {
                InState[4 * sbox + bit] = ((Y[sbox] >> (3 - bit)) & (0x1));
            }
        }
        
        int OutState[128];
        for (int bit = 0; bit < 128; bit++)
        {
            OutState[BitPermutation[bit]] = InState[bit];
        }
        
        for (int sbox = 0; sbox < 32; sbox++)
        {
            Y[sbox] = 0;
            for (int bit = 0; bit < 4; bit++)
            {
                Y[sbox] ^= (OutState[4 * sbox + bit] << (3 - bit));
            }
        }
        
        OutState[11] ^= ((RoundConstant[round] >> 0) & (0x1));
        OutState[14] ^= ((RoundConstant[round] >> 1) & (0x1));
        OutState[16] ^= ((RoundConstant[round] >> 2) & (0x1));
        OutState[32] ^= ((RoundConstant[round] >> 3) & (0x1));
        OutState[64] ^= ((RoundConstant[round] >> 4) & (0x1));
        OutState[105] ^= ((RoundConstant[round] >> 5) & (0x1));
        
        for (int group = 0; group < 8; group++)
        {
            X[group] = 0;
            for (int bit = 0; bit < 16; bit++)
            {
                X[group] ^= (OutState[16 * group + bit] << (15 - bit));
            }
        }
    }
    
    for (int group = 0; group < 8; group++)
    {
        X[group] ^= SubKey[35][group];
    }
    
    for (int group = 0; group < 8; group++)
    {
        Ciphertext[group] = X[group];
    }
}

// Decryption using 4-bit S-box
void BAKSHEESH_Dec(int Ciphertext[8], int SubKey[36][8], int Plaintext[8]) {
    int X[8];
    
    for (int group = 0; group < 8; group++) {
        X[group] = Ciphertext[group];
    }
    
    // Remove final round key
    for (int group = 0; group < 8; group++) {
        X[group] ^= SubKey[35][group];
    }
    
    // Decrypt 35 rounds in reverse
    for (int round = 34; round >= 0; round--) {
        // Convert to bits
        int OutState[128];
        for (int group = 0; group < 8; group++) {
            for (int bit = 0; bit < 16; bit++) {
                OutState[16 * group + bit] = (X[group] >> (15 - bit)) & (0x1);
            }
        }
        
        // Remove round constants
        OutState[11] ^= ((RoundConstant[round] >> 0) & (0x1));
        OutState[14] ^= ((RoundConstant[round] >> 1) & (0x1));
        OutState[16] ^= ((RoundConstant[round] >> 2) & (0x1));
        OutState[32] ^= ((RoundConstant[round] >> 3) & (0x1));
        OutState[64] ^= ((RoundConstant[round] >> 4) & (0x1));
        OutState[105] ^= ((RoundConstant[round] >> 5) & (0x1));
        
        // Inverse bit permutation (the forward table read backwards)
        int InState[128];
        for (int bit = 0; bit < 128; bit++) {
            InState[bit] = OutState[BitPermutation[bit]];
        }
        
        // Convert to nibbles
        int Y[32];
        for (int sbox = 0; sbox < 32; sbox++) {
            Y[sbox] = 0;
            for (int bit = 0; bit < 4; bit++) {
                Y[sbox] ^= (InState[4 * sbox + bit] << (3 - bit));
            }
        }
        
        // Apply inverse S-box
        for (int sbox = 0; sbox < 32; sbox++) {
            Y[sbox] = SboxInv[Y[sbox]];
        }
        
        // Reconstruct state
        for (int group = 0; group < 8; group++) {
            X[group] = 0;
            for (int sbox = 0; sbox < 4; sbox++) {
                X[group] ^= (Y[4 * group + sbox] << (4 * (3 - sbox)));
            }
        }
        
        // Remove round key
        for (int group = 0; group < 8; group++) {
            X[group] ^= SubKey[round][group];
        }
    }
    
    // Copy result
    for (int group = 0; group < 8; group++) {
        Plaintext[group] = X[group];
    }
}

// Helper function to parse hex string to nibble array (nibbles[0] is the least significant, i.e. the rightmost character)
void hex_to_nibbles(const char* hex_str, int nibbles[32]) {
    int len = strlen(hex_str);
    for (int i = 0; i < 32 && i < len; i++) {
        char c = hex_str[i];
        if (c >= '0' && c <= '9') nibbles[31 - i] = c - '0';
        else if (c >= 'a' && c <= 'f') nibbles[31 - i] = c - 'a' + 10;
        else if (c >= 'A' && c <= 'F') nibbles[31 - i] = c - 'A' + 10;
        else nibbles[31 - i] = 0;
    }
}

// Helper function to convert nibbles to 16-bit groups
// nibbles[0..3] -> groups[0] with nibbles[0] in the top four bits
void nibbles_to_groups(int nibbles[32], int groups[8]) {
    for (int g = 0; g < 8; g++) {
        groups[g] = (nibbles[g * 4] << 12) | (nibbles[g * 4 + 1] << 8) | 
                    (nibbles[g * 4 + 2] << 4) | nibbles[g * 4 + 3];
    }
}

// Helper function to convert 16-bit groups to nibbles
void groups_to_nibbles(int groups[8], int nibbles[32]) {
    for (int g = 0; g < 8; g++) {
        for (int n = 0; n < 4; n++) {
            nibbles[g * 4 + n] = (groups[g] >> (4 * (3 - n))) & 0xF;
        }
    }
}

// Print 16-bit groups as a hex string, most significant nibble first
void print_hex(int groups[8]) {
    int nibbles[32];
    groups_to_nibbles(groups, nibbles);
    for (int i = 31; i >= 0; i--) {
        printf("%x", nibbles[i]);
    }
}

// Read the test cases (key, plaintext, ciphertext) from a file
int load_cases(const char* path, char cases[][3][33], int max) {
    FILE* f = fopen(path, "r");
    char line[256];
    int n = 0;
    if (!f) return 0;
    while (n < max && fgets(line, sizeof(line), f)) {
        if (line[0] == '#') continue;
        if (sscanf(line, "| %*d | %32s | %32s | %32s |", cases[n][0], cases[n][1], cases[n][2]) == 3) n++;
    }
    fclose(f);
    return n;
}

int main(int argc, char** argv)
{
    // Test cases from testcases.md (or the file given as argument)
    static char cases[16][3][33];
    int n_cases = load_cases((argc > 1) ? argv[1] : "testcases.md", cases, 16);
    if (n_cases == 0) {
        cout << "No test cases found" << endl;
        return 1;
    }

    cout << "BAKSHEESH-GIFT Test Vector Verification" << endl;
    cout << "========================================" << endl;
    
    int passed = 0;
    int failed = 0;
    
    for (int t = 0; t < n_cases; t++) {
        // Parse hex strings to nibbles
        int key_nibbles[32], pt_nibbles[32], expected_ct_nibbles[32];
        hex_to_nibbles(cases[t][0], key_nibbles);
        hex_to_nibbles(cases[t][1], pt_nibbles);
        hex_to_nibbles(cases[t][2], expected_ct_nibbles);
        
        // Convert to 16-bit groups
        int Key[8], Plaintext[8], ExpectedCiphertext[8];
        nibbles_to_groups(key_nibbles, Key);
        nibbles_to_groups(pt_nibbles, Plaintext);
        nibbles_to_groups(expected_ct_nibbles, ExpectedCiphertext);
        
        // Encrypt
        int SubKey[36][8];
        int Ciphertext[8];
        KeySchedule(Key, SubKey);
        BAKSHEESH_Enc(Plaintext, SubKey, Ciphertext);
        
        // Verify encryption
        bool enc_match = true;
        for (int i = 0; i < 8; i++) {
            if (Ciphertext[i] != ExpectedCiphertext[i]) {
                enc_match = false;
                break;
            }
        }
        
        // Test decryption
        int Decrypted[8];
        BAKSHEESH_Dec(Ciphertext, SubKey, Decrypted);
        
        bool dec_match = true;
        for (int i = 0; i < 8; i++) {
            if (Decrypted[i] != Plaintext[i]) {
                dec_match = false;
                break;
            }
        }
        
        if (enc_match && dec_match) {
            cout << "Test " << (t + 1) << ": PASSED (Enc + Dec)" << endl;
            passed++;
        } else {
            cout << "Test " << (t + 1) << ": ";
            if (enc_match) {
                cout << "PASSED Encryption";
            } else {
                cout << "FAILED Encryption";
            }
            if (!dec_match) {
                cout << " | FAILED Decryption";
            }
            cout << endl;
            
            if (!enc_match) {
                cout << "  Key:      " << cases[t][0] << endl;
                cout << "  PT:       " << cases[t][1] << endl;
                cout << "  Expected: " << cases[t][2] << endl;
                cout << "  Got:      ";
                print_hex(Ciphertext);
                cout << endl;
            }
            if (!dec_match) {
                cout << "  Decrypted: ";
                print_hex(Decrypted);
                cout << endl;
                cout << "  Expected:  ";
                print_hex(Plaintext);
                cout << endl;
            }
            failed++;
        }
    }
    
    cout << endl << "Summary: " << passed << " passed, " << failed << " failed" << endl;
    
    if (failed == 0) {
        cout << "ALL TESTS PASSED - Baksheesh implementation verified" << endl;
    }
    
    return (failed == 0) ? 0 : 1;
}
