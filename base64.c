#include<stdint.h>
#include"base64.h"

char b64_table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
const char b64_lookup[256] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 62, -1, -1, -1, 63,
    52, 53, 54, 55, 56, 57, 58, 59, 60, 61, -1, -1, -1, -1, -1, -1,
    -1,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14,
    15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, -1, -1, -1, -1, -1,
    -1, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 
    41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, -1, -1, -1, -1, -1, 
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

int b64_encode(char dst[], const char src[], int n)
{
    const unsigned char *usrc;
    int dst_idx, src_idx;
    int padding;

    usrc = (const unsigned char*)src;
    dst_idx = src_idx = 0;
    
    while (src_idx + 3 <= n) {
        dst[dst_idx++] = b64_table[usrc[src_idx] >> 2];
        dst[dst_idx++] = b64_table[(usrc[src_idx+1] >> 4) | ((usrc[src_idx] & 0x03)) << 4];
        dst[dst_idx++] = b64_table[((usrc[src_idx+1] & 0x0F) << 2) | usrc[src_idx+2] >> 6];
        dst[dst_idx++] = b64_table[usrc[src_idx+2] & 0x3F];
        src_idx += 3;
    }
    if (src_idx < n) {
        padding = n - src_idx;
        dst[dst_idx++] = b64_table[usrc[src_idx] >> 2];
        dst[dst_idx++] = b64_table[((usrc[src_idx] & 0x03) << 4) | ((padding == 2) ? (usrc[src_idx+1] >> 4) : 0)];
        dst[dst_idx++] = (padding == 2) ? b64_table[(usrc[src_idx+1] & 0x0F) << 2] : '=';
        dst[dst_idx++] = '=';
    }
    return dst_idx;
}

// void b64_decode(char dst[], const char src[], int n)
// {
//     ;
// }