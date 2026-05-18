#include <iostream>
#include <iomanip>
#include <bitset>
#include <string>
// mohamed abdulrhman-20246096
//youssef mohamed-20245086
using namespace std;

// S-box: de lookup table asaseya f ay block cipher.
// Kol byte beyetbedel be byte tany (Substitution)
// Goal: "Confusion" -> keda mafesh 3elaka reyadeya ben el input wel output
const uint8_t s_box[256] = {
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76,
    0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0, 0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0,
    0xb7, 0xfd, 0x93, 0x26, 0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,
    0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2, 0xeb, 0x27, 0xb2, 0x75,
    0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0, 0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84,
    0x53, 0xd1, 0x00, 0xed, 0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,
    0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f, 0x50, 0x3c, 0x9f, 0xa8,
    0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5, 0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2,
    0xcd, 0x0c, 0x13, 0xec, 0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,
    0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14, 0xde, 0x5e, 0x0b, 0xdb,
    0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c, 0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79,
    0xe7, 0xc8, 0x37, 0x6d, 0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,
    0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f, 0x4b, 0xbd, 0x8b, 0x8a,
    0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e, 0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e,
    0xe1, 0xf8, 0x98, 0x11, 0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,
    0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f, 0xb0, 0x54, 0xbb, 0x16
};

// Rcon (Round Constants): bnesta5demha f enteaj el keys (Key Expansion)
// Goal: Break symmetry -> 3ashan kol round key yeb2a mokhtalef tmamn
const uint32_t Rcon[11] = {
    0x00000000, 0x01000000, 0x02000000, 0x04000000, 0x08000000,
    0x10000000, 0x20000000, 0x40000000, 0x80000000, 0x1B000000, 0x36000000
};

void printState(uint8_t state[4][4], string msg) {
    cout << "\n>>> " << msg << endl; // etba3 esm el khatwa delwa2ty
    for (int i = 0; i < 4; i++) { // lafet el rows (sofouf)
        for (int j = 0; j < 4; j++) { // lafet el columns (a3meda)
            cout << hex << setw(2) << setfill('0') << (int)state[i][j] << " "; // etba3 hex format
        }
        cout << endl; // enzel satr gdid
    }
}

// AddRoundKey: de el step elly btedakhal el "Secret Key" fel mawdou3
void AddRoundKey(uint8_t state[4][4], uint8_t key[4][4]) {
    for (int i = 0; i < 4; i++) // loop rows
        for (int j = 0; j < 4; j++) // loop columns
            state[i][j] ^= key[i][j]; // XOR state ma3 el key (dah reversible encryption)
}

// SubBytes: badel kol byte b wa7ed tany men el S-box lookup table
// Faidetha: Confusion -> law 3'ayart byte wa7ed, el natega tetaqlib kaman
void SubBytes(uint8_t state[4][4]) {
    for (int i = 0; i < 4; i++) // loop rows
        for (int j = 0; j < 4; j++) // loop columns
            state[i][j] = s_box[state[i][j]]; // replace byte men el S-box
}

// ShiftRows: bet3mel cyclic shift lel rows (linear mixing)
// Row 1: shift 1, Row 2: shift 2, Row 3: shift 3
// Faidetha: Diffusion -> betwaza3 el data horizontal (bel 3ard)
void ShiftRows(uint8_t state[4][4]) {
    uint8_t temp[4]; // temp buffer lel row elly shaghalin feh
    for (int i = 1; i < 4; i++) { // skip row 0 (sabit)
        for (int j = 0; j < 4; j++) // loop columns
            temp[j] = state[i][(j + i) % 4]; // e3mel rotate le el shimal (left shift)
        for (int j = 0; j < 4; j++) // loop columns tani
            state[i][j] = temp[j]; // raga3 el row el metshafit lel state
    }
}

// xtime: dah darb polynomial f 2 gowa Galois Field GF(2^8)
// Law overflow (bit 7 b 1), ben3mel XOR ma3 0x1b (reduction polynomial)
uint8_t xtime(uint8_t x) {
    return ((x << 1) ^ (((x >> 7) & 1) * 0x1b)); // standard AES math operation
}

// MixColumns: Matrix multiplication (darb column f matrix saba3)
// Faidetha: Strong Diffusion -> ay taghyer f byte wa7ed beysemma3 f kol bytes el column
void MixColumns(uint8_t state[4][4]) {
    for (int i = 0; i < 4; i++) { // loop kol column
        uint8_t a = state[0][i]; // row 0 byte
        uint8_t b = state[1][i]; // row 1 byte
        uint8_t c = state[2][i]; // row 2 byte
        uint8_t d = state[3][i]; // row 3 byte

        // Matrix multiplication equations (standard f AES)
        state[0][i] = xtime(a) ^ (xtime(b) ^ b) ^ c ^ d; // result row 0
        state[1][i] = a ^ xtime(b) ^ (xtime(c) ^ c) ^ d; // result row 1
        state[2][i] = a ^ b ^ xtime(c) ^ (xtime(d) ^ d); // result row 2
        state[3][i] = (xtime(a) ^ a) ^ b ^ c ^ xtime(d); // result row 3
    }
}

// KeyExpansion: beta5od el main key (16 bytes) we tewaled menha 10 keys zyada
void KeyExpansion(uint8_t key[16], uint8_t roundKeys[11][4][4]) {
    uint32_t w[44]; // 44 words (kol word 4 bytes)
    for (int i = 0; i < 4; i++) // split el original key le 4 words
        w[i] = (key[4 * i] << 24) | (key[4 * i + 1] << 16) | (key[4 * i + 2] << 8) | key[4 * i + 3];

    for (int i = 4; i < 44; i++) { // entej ba2y el keys
        uint32_t temp = w[i - 1]; // temp word men elly ablo
        if (i % 4 == 0) { // law rabe3 word (Core operation)
            temp = (temp << 8) | (temp >> 24); // RotWord: rotate left 1 byte
            temp = (s_box[(temp >> 24) & 0xff] << 24) |
                (s_box[(temp >> 16) & 0xff] << 16) |
                (s_box[(temp >> 8) & 0xff] << 8) |
                s_box[temp & 0xff]; // SubWord: apply S-box le kol byte
            temp ^= Rcon[i / 4]; // XOR ma3 Round Constant
        }
        w[i] = w[i - 4] ^ temp; // XOR ma3 word mn 4 khatawat fatet
    }

    for (int r = 0; r < 11; r++) // 11 sub-keys total
        for (int c = 0; c < 4; c++) { // transform words le matrix shape
            roundKeys[r][0][c] = (w[r * 4 + c] >> 24) & 0xff; // top byte
            roundKeys[r][1][c] = (w[r * 4 + c] >> 16) & 0xff; // second byte
            roundKeys[r][2][c] = (w[r * 4 + c] >> 8) & 0xff;  // third byte
            roundKeys[r][3][c] = w[r * 4 + c] & 0xff;         // bottom byte
        }
}

int main() {
    uint8_t plaintext[16] = { // input elly 3ayzin neshaffaro
        0x32, 0x43, 0xf6, 0xa8, 0x88, 0x5a, 0x30, 0x8d,
        0x31, 0x31, 0x98, 0xa2, 0xe0, 0x37, 0x07, 0x34
    };

    uint8_t key[16] = { // original secret key
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };

    uint8_t state[4][4]; // el matrix elly aes elbetet3mel 3aleha (AES State)
    uint8_t roundKeys[11][4][4]; // buffer le kol el sub-keys

    for (int i = 0; i < 4; i++) // Loop 3ashan ne7awel plaintext le Matrix
        for (int j = 0; j < 4; j++) // filling matrix column by column
            state[j][i] = plaintext[i * 4 + j]; // Column-major fill order (AES standard)

    KeyExpansion(key, roundKeys); // generate kol el sub-keys (Round Keys)

    AddRoundKey(state, roundKeys[0]); // Round 0: Initial key addition (White-box step)

    for (int r = 1; r <= 9; r++) { // Main encryption loop (Rounds 1 to 9)
        SubBytes(state);   // confuse bytes using S-box
        ShiftRows(state);  // diffuse data horizontally
        MixColumns(state); // diffuse data vertically (darb matrix)
        AddRoundKey(state, roundKeys[r]); // mix el current round key
    }

    // Final Round (Round 10): No MixColumns step (Security design choice)
    SubBytes(state); // final substitution
    ShiftRows(state); // final shifting
    AddRoundKey(state, roundKeys[10]); // final key addition

    printState(state, "Final Ciphertext"); // etba3 nateget el encryption f a5er el loop

    return 0; // program end
}
//be basta elcode sh8al keda plaintext---->state (be yeconvere le matrix)---->round 0 gen round key----->round 1 to 9 (sub bytes--->shifit rows---->--->mixcolmuns---->addroundkey)----> round 10(final round sub byets then shiftrow then add round key msh lazem mixing bas keda ba3dyha 
