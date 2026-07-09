#include<stdint.h>
#include<string.h>
#include"base64.h"

char *b64_table = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

void b64_encode(uint8_t dst[4], uint8_t src[3], uint8_t n)
{
    dst[0] = b64_table[src[0] >> 2];
    if (n == 3) {
        dst[1] = b64_table[(src[1] >> 4) | ((src[0] & 0x03)) << 4];
        dst[2] = b64_table[((src[1] & 0x0F) << 2) | src[2] >> 6];
        dst[3] = b64_table[src[2] & 0x3F];
    }
    else if (n < 3) {
        if (n == 2) {
            dst[1] = b64_table[(src[1] >> 4) | ((src[0] & 0x03)) << 4];
            dst[2] = b64_table[((src[1] & 0x0F) << 2)];
        }
        if (n == 1) {
            dst[1] = b64_table[((src[0] & 0x03)) << 4];
            dst[2] = '=';
        }
        dst[3] = '=';
    }
    else return;
}