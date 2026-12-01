#include "des.h"

const int IP[64] = {
    58, 50, 42, 34, 26, 18, 10, 2,
    60, 52, 44, 36, 28, 20, 12, 4,
    62, 54, 46, 38, 30, 22, 14, 6,
    64, 56, 48, 40, 32, 24, 16, 8,
    57, 49, 41, 33, 25, 17,  9, 1,
    59, 51, 43, 35, 27, 19, 11, 3,
    61, 53, 45, 37, 29, 21, 13, 5,
    63, 55, 47, 39, 31, 23, 15, 7
};

const int FP[64] = {
    40, 8, 48, 16, 56, 24, 64, 32,
    39, 7, 47, 15, 55, 23, 63, 31,
    38, 6, 46, 14, 54, 22, 62, 30,
    37, 5, 45, 13, 53, 21, 61, 29,
    36, 4, 44, 12, 52, 20, 60, 28,
    35, 3, 43, 11, 51, 19, 59, 27,
    34, 2, 42, 10, 50, 18, 58, 26,
    33, 1, 41,  9, 49, 17, 57, 25
};

const int E[48] = {
    32,  1,  2,  3,  4,  5,
     4,  5,  6,  7,  8,  9,
     8,  9, 10, 11, 12, 13,
    12, 13, 14, 15, 16, 17,
    16, 17, 18, 19, 20, 21,
    20, 21, 22, 23, 24, 25,
    24, 25, 26, 27, 28, 29,
    28, 29, 30, 31, 32,  1
};

const int P[32] = {
    16,  7, 20, 21, 29, 12, 28, 17,
     1, 15, 23, 26,  5, 18, 31, 10,
     2,  8, 24, 14, 32, 27,  3,  9,
    19, 13, 30,  6, 22, 11,  4, 25
};

const int PC1[56] = {
    57, 49, 41, 33, 25, 17,  9,  1, 58, 50, 42, 34, 26, 18,
    10,  2, 59, 51, 43, 35, 27, 19, 11,  3, 60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15,  7, 62, 54, 46, 38, 30, 22,
    14,  6, 61, 53, 45, 37, 29, 21, 13,  5, 28, 20, 12,  4
};

const int PC2[48] = {
    14, 17, 11, 24,  1,  5,  3, 28, 15,  6, 21, 10,
    23, 19, 12,  4, 26,  8, 16,  7, 27, 20, 13,  2,
    41, 52, 31, 37, 47, 55, 30, 40, 51, 45, 33, 48,
    44, 49, 39, 56, 34, 53, 46, 42, 50, 36, 29, 32
};

const int SO_BUOC_DICH[16] = {1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1};

const int S_BOXES[8][4][16] = {
    {
        {14,  4, 13,  1,  2, 15, 11,  8,  3, 10,  6, 12,  5,  9,  0,  7},
        { 0, 15,  7,  4, 14,  2, 13,  1, 10,  6, 12, 11,  9,  5,  3,  8},
        { 4,  1, 14,  8, 13,  6,  2, 11, 15, 12,  9,  7,  3, 10,  5,  0},
        {15, 12,  8,  2,  4,  9,  1,  7,  5, 11,  3, 14, 10,  0,  6, 13}
    },
    {
        {15,  1,  8, 14,  6, 11,  3,  4,  9,  7,  2, 13, 12,  0,  5, 10},
        { 3, 13,  4,  7, 15,  2,  8, 14, 12,  0,  1, 10,  6,  9, 11,  5},
        { 0, 14,  7, 11, 10,  4, 13,  1,  5,  8, 12,  6,  9,  3,  2, 15},
        {13,  8, 10,  1,  3, 15,  4,  2, 11,  6,  7, 12,  0,  5, 14,  9}
    },
    {
        {10,  0,  9, 14,  6,  3, 15,  5,  1, 13, 12,  7, 11,  4,  2,  8},
        {13,  7,  0,  9,  3,  4,  6, 10,  2,  8,  5, 14, 12, 11, 15,  1},
        {13,  6,  4,  9,  8, 15,  3,  0, 11,  1,  2, 12,  5, 10, 14,  7},
        { 1, 10, 13,  0,  6,  9,  8,  7,  4, 15, 14,  3, 11,  5,  2, 12}
    },
    {
        { 7, 13, 14,  3,  0,  6,  9, 10,  1,  2,  8,  5, 11, 12,  4, 15},
        {13,  8, 11,  5,  6, 15,  0,  3,  4,  7,  2, 12,  1, 10, 14,  9},
        {10,  6,  9,  0, 12, 11,  7, 13, 15,  1,  3, 14,  5,  2,  8,  4},
        { 3, 15,  0,  6, 10,  1, 13,  8,  9,  4,  5, 11, 12,  7,  2, 14}
    },
    {
        { 2, 12,  4,  1,  7, 10, 11,  6,  8,  5,  3, 15, 13,  0, 14,  9},
        {14, 11,  2, 12,  4,  7, 13,  1,  5,  0, 15, 10,  3,  9,  8,  6},
        { 4,  2,  1, 11, 10, 13,  7,  8, 15,  9, 12,  5,  6,  3,  0, 14},
        {11,  8, 12,  7,  1, 14,  2, 13,  6, 15,  0,  9, 10,  4,  5,  3}
    },
    {
        {12,  1, 10, 15,  9,  2,  6,  8,  0, 13,  3,  4, 14,  7,  5, 11},
        {10, 15,  4,  2,  7, 12,  9,  5,  6,  1, 13, 14,  0, 11,  3,  8},
        { 9, 14, 15,  5,  2,  8, 12,  3,  7,  0,  4, 10,  1, 13, 11,  6},
        { 4,  3,  2, 12,  9,  5, 15, 10, 11, 14,  1,  7,  6,  0,  8, 13}
    },
    {
        { 4, 11,  2, 14, 15,  0,  8, 13,  3, 12,  9,  7,  5, 10,  6,  1},
        {13,  0, 11,  7,  4,  9,  1, 10, 14,  3,  5, 12,  2, 15,  8,  6},
        { 1,  4, 11, 13, 12,  3,  7, 14, 10, 15,  6,  8,  0,  5,  9,  2},
        { 6, 11, 13,  8,  1,  4, 10,  7,  9,  5,  0, 15, 14,  2,  3, 12}
    },
    {
        {13,  2,  8,  4,  6, 15, 11,  1, 10,  9,  3, 14,  5,  0, 12,  7},
        { 1, 15, 13,  8, 10,  3,  7,  4, 12,  5,  6, 11,  0, 14,  9,  2},
        { 7, 11,  4,  1,  9, 12, 14,  2,  0,  6, 10, 13, 15,  3,  5,  8},
        { 2,  1, 14,  7,  4, 10,  8, 13, 15, 12,  9,  0,  3,  5,  6, 11}
    }
};

void hex_sang_bit(const char *hex, int bits[], int so_bit) {
    int i, k, val;
    for (i = 0; i < so_bit / 4; i++) {
        if (hex[i] >= '0' && hex[i] <= '9') val = hex[i] - '0';
        else if (hex[i] >= 'A' && hex[i] <= 'F') val = hex[i] - 'A' + 10;
        else if (hex[i] >= 'a' && hex[i] <= 'f') val = hex[i] - 'a' + 10;
        else val = 0;

        for (k = 3; k >= 0; k--) {
            bits[i * 4 + k] = val % 2;
            val = val / 2;
        }
    }
}

void bit_sang_hex(const int bits[], int so_bit, char *hex_out) {
    int i, k, val;
    const char bang_hex[] = "0123456789ABCDEF";
    for (i = 0; i < so_bit / 4; i++) {
        val = 0;
        for (k = 0; k < 4; k++) {
            val += bits[i * 4 + k] * (int)(pow(2.0, 3 - k) + 0.5);
        }
        hex_out[i] = bang_hex[val];
    }
    hex_out[so_bit / 4] = '\0';
}

void bytes_sang_bit(const unsigned char bytes[], int so_byte, int bits[]) {
    int i, k, val;
    for (i = 0; i < so_byte; i++) {
        val = bytes[i];
        for (k = 7; k >= 0; k--) {
            bits[i * 8 + k] = val % 2;
            val = val / 2;
        }
    }
}

void bit_sang_bytes(const int bits[], int so_bit, unsigned char bytes[]) {
    int i, k, val;
    for (i = 0; i < so_bit / 8; i++) {
        val = 0;
        for (k = 0; k < 8; k++) {
            val += bits[i * 8 + k] * (int)(pow(2.0, 7 - k) + 0.5);
        }
        bytes[i] = (unsigned char)val;
    }
}

void sinh_16_khoa_con(const int khoa_64[64], int khoa_con[16][48]) {
    int C[28], D[28], CD[56];
    int i, r, s, tam;

    for (i = 0; i < 28; i++) {
        C[i] = khoa_64[PC1[i] - 1];
        D[i] = khoa_64[PC1[i + 28] - 1];
    }

    for (r = 0; r < 16; r++) {
        for (s = 0; s < SO_BUOC_DICH[r]; s++) {
            tam = C[0];
            for (i = 0; i < 27; i++) C[i] = C[i + 1];
            C[27] = tam;

            tam = D[0];
            for (i = 0; i < 27; i++) D[i] = D[i + 1];
            D[27] = tam;
        }

        for (i = 0; i < 28; i++) {
            CD[i] = C[i];
            CD[i + 28] = D[i];
        }

        for (i = 0; i < 48; i++) {
            khoa_con[r][i] = CD[PC2[i] - 1];
        }
    }
}

void ham_feistel_f(const int nua_phai[32], const int khoa_48[48], int ket_qua[32]) {
    int er[48], s_out[32];
    int i, k, hang, cot, val;

    for (i = 0; i < 48; i++) {
        er[i] = nua_phai[E[i] - 1] ^ khoa_48[i];
    }

    for (i = 0; i < 8; i++) {
        hang = er[i * 6] * 2 + er[i * 6 + 5];
        cot = er[i * 6 + 1] * 8 + er[i * 6 + 2] * 4 + er[i * 6 + 3] * 2 + er[i * 6 + 4];
        val = S_BOXES[i][hang][cot];

        for (k = 3; k >= 0; k--) {
            s_out[i * 4 + k] = val % 2;
            val = val / 2;
        }
    }

    for (i = 0; i < 32; i++) {
        ket_qua[i] = s_out[P[i] - 1];
    }
}

void ma_hoa_khoi_des(const int ban_ro[64], const int khoa[64], int ban_ma[64]) {
    int khoa_con[16][48];
    int L[32], R[32], L_cu[32], f[32], ghep[64];
    int i, r;

    sinh_16_khoa_con(khoa, khoa_con);

    for (i = 0; i < 32; i++) {
        L[i] = ban_ro[IP[i] - 1];
        R[i] = ban_ro[IP[i + 32] - 1];
    }

    for (r = 0; r < 16; r++) {
        for (i = 0; i < 32; i++) L_cu[i] = L[i];
        for (i = 0; i < 32; i++) L[i] = R[i];
        ham_feistel_f(R, khoa_con[r], f);
        for (i = 0; i < 32; i++) R[i] = L_cu[i] ^ f[i];
    }

    for (i = 0; i < 32; i++) {
        ghep[i] = R[i];
        ghep[i + 32] = L[i];
    }

    for (i = 0; i < 64; i++) {
        ban_ma[i] = ghep[FP[i] - 1];
    }
}

void giai_ma_khoi_des(const int ban_ma[64], const int khoa[64], int ban_ro[64]) {
    int khoa_con[16][48];
    int L[32], R[32], L_cu[32], f[32], ghep[64];
    int i, r;

    sinh_16_khoa_con(khoa, khoa_con);

    for (i = 0; i < 32; i++) {
        L[i] = ban_ma[IP[i] - 1];
        R[i] = ban_ma[IP[i + 32] - 1];
    }

    for (r = 0; r < 16; r++) {
        for (i = 0; i < 32; i++) L_cu[i] = L[i];
        for (i = 0; i < 32; i++) L[i] = R[i];
        ham_feistel_f(R, khoa_con[15 - r], f);
        for (i = 0; i < 32; i++) R[i] = L_cu[i] ^ f[i];
    }

    for (i = 0; i < 32; i++) {
        ghep[i] = R[i];
        ghep[i + 32] = L[i];
    }

    for (i = 0; i < 64; i++) {
        ban_ro[i] = ghep[FP[i] - 1];
    }
}

int ma_hoa_des_cbc(const unsigned char ban_ro[], int do_dai_ro, const int khoa[64], const int iv[64], unsigned char ban_ma[]) {
    unsigned char dem[2048];
    int pad = 8 - (do_dai_ro % 8);
    int tong = do_dai_ro + pad;
    int truoc[64], khoi_m[64], dau_vao[64], khoi_c[64];
    int i, k;

    for (i = 0; i < do_dai_ro; i++) dem[i] = ban_ro[i];
    for (i = do_dai_ro; i < tong; i++) dem[i] = (unsigned char)pad;
    for (i = 0; i < 64; i++) truoc[i] = iv[i];

    for (k = 0; k < tong / 8; k++) {
        bytes_sang_bit(&dem[k * 8], 8, khoi_m);
        for (i = 0; i < 64; i++) dau_vao[i] = khoi_m[i] ^ truoc[i];
        ma_hoa_khoi_des(dau_vao, khoa, khoi_c);
        bit_sang_bytes(khoi_c, 64, &ban_ma[k * 8]);
        for (i = 0; i < 64; i++) truoc[i] = khoi_c[i];
    }

    return tong;
}

int giai_ma_des_cbc(const unsigned char ban_ma[], int do_dai_ma, const int khoa[64], const int iv[64], unsigned char ban_ro[]) {
    unsigned char dem[2048];
    int truoc[64], khoi_c[64], tam[64], khoi_m[64];
    int i, k, pad;

    for (i = 0; i < 64; i++) truoc[i] = iv[i];

    for (k = 0; k < do_dai_ma / 8; k++) {
        bytes_sang_bit(&ban_ma[k * 8], 8, khoi_c);
        giai_ma_khoi_des(khoi_c, khoa, tam);
        for (i = 0; i < 64; i++) khoi_m[i] = tam[i] ^ truoc[i];
        bit_sang_bytes(khoi_m, 64, &dem[k * 8]);
        for (i = 0; i < 64; i++) truoc[i] = khoi_c[i];
    }

    pad = dem[do_dai_ma - 1];
    for (i = 0; i < do_dai_ma - pad; i++) ban_ro[i] = dem[i];
    ban_ro[do_dai_ma - pad] = '\0';

    return do_dai_ma - pad;
}