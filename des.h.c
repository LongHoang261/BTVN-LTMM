#ifndef DES_H
#define DES_H

#include <stdio.h>
#include <math.h>

extern const int IP[64];
extern const int FP[64];
extern const int E[48];
extern const int P[32];
extern const int PC1[56];
extern const int PC2[48];
extern const int SO_BUOC_DICH[16];
extern const int S_BOXES[8][4][16];

void hex_sang_bit(const char *hex, int bits[], int so_bit);
void bit_sang_hex(const int bits[], int so_bit, char *hex_out);
void bytes_sang_bit(const unsigned char bytes[], int so_byte, int bits[]);
void bit_sang_bytes(const int bits[], int so_bit, unsigned char bytes[]);

void sinh_16_khoa_con(const int khoa_64[64], int khoa_con[16][48]);
void ham_feistel_f(const int nua_phai[32], const int khoa_48[48], int ket_qua[32]);

void ma_hoa_khoi_des(const int ban_ro[64], const int khoa[64], int ban_ma[64]);
void giai_ma_khoi_des(const int ban_ma[64], const int khoa[64], int ban_ro[64]);

int ma_hoa_des_cbc(const unsigned char ban_ro[], int do_dai_ro, const int khoa[64], const int iv[64], unsigned char ban_ma[]);
int giai_ma_des_cbc(const unsigned char ban_ma[], int do_dai_ma, const int khoa[64], const int iv[64], unsigned char ban_ro[]);

#endif