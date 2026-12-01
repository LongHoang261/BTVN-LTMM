#include "des.h"

int main(void) {
    int p[64], k[64], c[64], p_giai[64], iv[64];
    char hex_out[17];

    // Kiem tra DES 1 khoi
    hex_sang_bit("0123456789ABCDEF", p, 64);
    hex_sang_bit("133457799BBCDFF1", k, 64);

    ma_hoa_khoi_des(p, k, c);
    bit_sang_hex(c, 64, hex_out);
    printf("Ma hoa 1 khoi : %s\n", hex_out);

    giai_ma_khoi_des(c, k, p_giai);
    bit_sang_hex(p_giai, 64, hex_out);
    printf("Giai ma 1 khoi: %s\n\n", hex_out);

    // Kiem tra DES-CBC
    unsigned char thong_diep[] = "Xin chao LTMM! DES CBC";
    unsigned char ban_ma[256], ban_ro[256];
    int i, do_dai_ma, do_dai_ro;

    hex_sang_bit("0123456789ABCDEF", iv, 64);
    do_dai_ma = ma_hoa_des_cbc(thong_diep, 22, k, iv, ban_ma);

    printf("Ban ma CBC (%d byte): ", do_dai_ma);
    for (i = 0; i < do_dai_ma; i++) printf("%02X", ban_ma[i]);
    printf("\n");

    do_dai_ro = giai_ma_des_cbc(ban_ma, do_dai_ma, k, iv, ban_ro);
    printf("Giai ma CBC (%d byte): %s\n", do_dai_ro, ban_ro);

    return 0;
}