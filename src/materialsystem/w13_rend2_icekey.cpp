#include "tier0/platform.h"

namespace IceCipherKey
{

struct IceKeySubkey { unsigned int val[3]; };

struct IceKey
{
    int _size;
    int _rounds;
    IceKeySubkey* _keysched;
};

// Expands 8 consecutive ICE cipher round subkeys from key bits using the rotation table.
// @decomp va=0x14042a280 symbol=IceKey_scheduleBuild_14042A280 status=cleaned name=IceKey::scheduleBuild subsys=rendering
extern "C" void IceKey_scheduleBuild_14042A280(IceKey* self, unsigned short* kb, int n, const int* keyrot)
{
    for (int i = 0; i < 8; ++i)
    {
        int kr = keyrot[i];
        IceKeySubkey* isk = &self->_keysched[n + i];
        for (int j = 0; j < 3; ++j)
            isk->val[j] = 0;

        for (int j = 0; j < 15; ++j)
        {
            unsigned int* curr_sk = &isk->val[j % 3];
            for (int k = 0; k < 4; ++k)
            {
                unsigned short* curr_kb = &kb[(kr + k) & 3];
                unsigned int bit = *curr_kb & 1;
                *curr_sk = (*curr_sk << 1) | bit;
                *curr_kb = (*curr_kb >> 1) | ((bit ^ 1) << 15);
            }
        }
    }
}

static __forceinline unsigned int IceGfMult(unsigned int a, unsigned int b, unsigned int m)
{
    unsigned int res = 0;
    while (b)
    {
        if (b & 1)
            res ^= a;
        a <<= 1;
        b >>= 1;
        if (a >= 256)
            a ^= m;
    }
    return res;
}

// Computes b^7 in GF(2^8) modulo irreducible polynomial m for ICE S-box construction.
// @decomp va=0x140429de0 symbol=IceKey_gf_exp7_140429DE0 status=cleaned name=IceKey_GfExp7 subsys=rendering
extern "C" unsigned int IceKey_gf_exp7_140429DE0(unsigned int b, unsigned int m)
{
    if (b == 0)
        return 0;
    unsigned int x = IceGfMult(b, b, m);
    x = IceGfMult(b, x, m);
    x = IceGfMult(x, x, m);
    return IceGfMult(b, x, m);
}

} // namespace IceCipherKey
