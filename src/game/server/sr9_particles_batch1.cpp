#include "tier0/platform.h"

struct ParticleState_140BAE810
{
    u32 pad_00[141];
    u32 m_nFlags; // 0x234
};

// @decomp va=0x140bae810 symbol=Func_140BAE810 status=cleaned name=sub_140bae810 subsys=particles
extern "C" DECOMP_NOINLINE u32 Func_140BAE810(const ParticleState_140BAE810* state, u32* outPos, float* outInfo)
{
    const u32* s = reinterpret_cast<const u32*>(state);
    u32 res;
    float last;
    if (static_cast<bool>((state->m_nFlags >> 1) & 1))
    {
        outPos[0] = s[6533];
        outPos[1] = s[6534];
        outPos[2] = s[6535];
        reinterpret_cast<u32*>(outInfo)[0] = s[6536];
        res = s[6537];
        reinterpret_cast<u32*>(outInfo)[1] = res;
        last = reinterpret_cast<const float*>(s)[6538];
    }
    else
    {
        outPos[0] = s[6527];
        outPos[1] = s[6528];
        outPos[2] = s[6529];
        reinterpret_cast<u32*>(outInfo)[0] = s[6530];
        res = s[6531];
        reinterpret_cast<u32*>(outInfo)[1] = res;
        last = reinterpret_cast<const float*>(s)[6532];
    }
    outInfo[2] = last;
    return res;
}
