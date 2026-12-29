#include "tier0/platform.h"
#include <intrin.h>

#define F(x,y,z) ((z) ^ ((x) & ((y) ^ (z))))
#define G(x,y,z) ((y) ^ ((z) & ((x) ^ (y))))
#define H(x,y,z) ((x) ^ (y) ^ (z))
#define I(x,y,z) ((y) ^ ((x) | ~(z)))
#define STEP(f,a,b,c,d,x,t,s) a += f(b,c,d) + x + t; a = ((a << (s)) | (a >> (32 - (s)))) + b

// @decomp va=0x14046e150 symbol=MD5Transform_14046E150 status=cleaned name=MD5Transform subsys=engine_core
extern "C" void MD5Transform_14046E150(u32* state, const u32* block)
{
    u32 a = state[0], b = state[1], c = state[2], d = state[3];

    STEP(F, a, b, c, d, block[0], 0xd76aa478u, 7);
    STEP(F, d, a, b, c, block[1], 0xe8c7b756u, 12);
    STEP(F, c, d, a, b, block[2], 0x242070dbu, 17);
    STEP(F, b, c, d, a, block[3], 0xc1bdceeeu, 22);
    STEP(F, a, b, c, d, block[4], 0xf57c0fafu, 7);
    STEP(F, d, a, b, c, block[5], 0x4787c62au, 12);
    STEP(F, c, d, a, b, block[6], 0xa8304613u, 17);
    STEP(F, b, c, d, a, block[7], 0xfd469501u, 22);
    STEP(F, a, b, c, d, block[8], 0x698098d8u, 7);
    STEP(F, d, a, b, c, block[9], 0x8b44f7afu, 12);
    STEP(F, c, d, a, b, block[10], 0xffff5bb1u, 17);
    STEP(F, b, c, d, a, block[11], 0x895cd7beu, 22);
    STEP(F, a, b, c, d, block[12], 0x6b901122u, 7);
    STEP(F, d, a, b, c, block[13], 0xfd987193u, 12);
    STEP(F, c, d, a, b, block[14], 0xa679438eu, 17);
    STEP(F, b, c, d, a, block[15], 0x49b40821u, 22);

    STEP(G, a, b, c, d, block[1], 0xf61e2562u, 5);
    STEP(G, d, a, b, c, block[6], 0xc040b340u, 9);
    STEP(G, c, d, a, b, block[11], 0x265e5a51u, 14);
    STEP(G, b, c, d, a, block[0], 0xe9b6c7aau, 20);
    STEP(G, a, b, c, d, block[5], 0xd62f105du, 5);
    STEP(G, d, a, b, c, block[10], 0x02441453u, 9);
    STEP(G, c, d, a, b, block[15], 0xd8a1e681u, 14);
    STEP(G, b, c, d, a, block[4], 0xe7d3fbc8u, 20);
    STEP(G, a, b, c, d, block[9], 0x21e1cde6u, 5);
    STEP(G, d, a, b, c, block[14], 0xc33707d6u, 9);
    STEP(G, c, d, a, b, block[3], 0xf4d50d87u, 14);
    STEP(G, b, c, d, a, block[8], 0x455a14edu, 20);
    STEP(G, a, b, c, d, block[13], 0xa9e3e905u, 5);
    STEP(G, d, a, b, c, block[2], 0xfcefa3f8u, 9);
    STEP(G, c, d, a, b, block[7], 0x676f02d9u, 14);
    STEP(G, b, c, d, a, block[12], 0x8d2a4c8au, 20);

    STEP(H, a, b, c, d, block[5], 0xfffa3942u, 4);
    STEP(H, d, a, b, c, block[8], 0x8771f681u, 11);
    STEP(H, c, d, a, b, block[11], 0x6d9d6122u, 16);
    STEP(H, b, c, d, a, block[14], 0xfde5380cu, 23);
    STEP(H, a, b, c, d, block[1], 0xa4beea44u, 4);
    STEP(H, d, a, b, c, block[4], 0x4bdecfa9u, 11);
    STEP(H, c, d, a, b, block[7], 0xf6bb4b60u, 16);
    STEP(H, b, c, d, a, block[10], 0xbebfbc70u, 23);
    STEP(H, a, b, c, d, block[13], 0x289b7ec6u, 4);
    STEP(H, d, a, b, c, block[0], 0xeaa127fau, 11);
    STEP(H, c, d, a, b, block[3], 0xd4ef3085u, 16);
    STEP(H, b, c, d, a, block[6], 0x04881d05u, 23);
    STEP(H, a, b, c, d, block[9], 0xd9d4d039u, 4);
    STEP(H, d, a, b, c, block[12], 0xe6db99e5u, 11);
    STEP(H, c, d, a, b, block[15], 0x1fa27cf8u, 16);
    STEP(H, b, c, d, a, block[2], 0xc4ac5665u, 23);

    STEP(I, a, b, c, d, block[0], 0xf4292244u, 6);
    STEP(I, d, a, b, c, block[7], 0x432aff97u, 10);
    STEP(I, c, d, a, b, block[14], 0xab9423a7u, 15);
    STEP(I, b, c, d, a, block[5], 0xfc93a039u, 21);
    STEP(I, a, b, c, d, block[12], 0x655b59c3u, 6);
    STEP(I, d, a, b, c, block[3], 0x8f0ccc92u, 10);
    STEP(I, c, d, a, b, block[10], 0xffeff47du, 15);
    STEP(I, b, c, d, a, block[1], 0x85845dd1u, 21);
    STEP(I, a, b, c, d, block[8], 0x6fa87e4fu, 6);
    STEP(I, d, a, b, c, block[15], 0xfe2ce6e0u, 10);
    STEP(I, c, d, a, b, block[6], 0xa3014314u, 15);
    STEP(I, b, c, d, a, block[13], 0x4e0811a1u, 21);
    STEP(I, a, b, c, d, block[4], 0xf7537e82u, 6);
    STEP(I, d, a, b, c, block[11], 0xbd3af235u, 10);
    STEP(I, c, d, a, b, block[2], 0x2ad7d2bbu, 15);
    STEP(I, b, c, d, a, block[9], 0xeb86d391u, 21);

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
}

#undef STEP
#undef F
#undef G
#undef H
#undef I
