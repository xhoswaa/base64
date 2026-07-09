#ifndef BASE64_H
#define BASE64_H

#include<stdint.h>

void b64_encode(uint8_t dst[4], uint8_t src[3], uint8_t n);

#endif