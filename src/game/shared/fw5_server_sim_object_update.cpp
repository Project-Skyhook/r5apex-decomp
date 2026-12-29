// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Updates a server physics/combat object's active simulation state and flushes queued points.
#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct CGlobalVars
{
    u8 pad_00[0x10];
    float m_flCurTime;
    u8 pad_14[0x1C];
    float m_flFrameTime;
};

struct CSimObject
{
    u8 pad_00[0x328];
    u8 m_sub328[0x7E8];  // +0x328 (0xCA * 4)
    u8 m_subB10[0x08];   // +0xB10 (0x2C4 * 4)
    u8 m_bActive;        // +0xB18 (0x2C6 * 4)
    u8 pad_B19[0x03];
    int m_nB1C;          // +0xB1C
    u8 pad_B20[0x218];
    u32 m_nEnabled;      // +0xD38 (0x34E * 4)
    u8 pad_D3C[0x114];
    int m_nE50;          // +0xE50
    u8 pad_E54[0x04];
    u32 m_nZeroE58;      // +0xE58 (0x396 * 4)
    u8 pad_E5C[0x1F4];
    u8 m_b1050;          // +0x1050
    u8 pad_1051[0x07];
    Vector* m_pPoints;   // +0x1058 (0x416 * 4)
    u8 pad_1060[0xD8];
    long long m_nCount;  // +0x1138 (0x44E * 4)
    float m_flTimer;     // +0x1140 (0x450 * 4)
};
} // namespace

extern "C" CGlobalVars* g_Global_14D4EC368;
extern "C" u8 g_Global_167215060[];

extern "C" void sub_140B73330(void* coll, void* mins, void* maxs);
extern "C" void sub_140DE3350_Real(CSimObject* self);
extern "C" void sub_140DE34A0_Real(CSimObject* self);

static DECOMP_NOINLINE void sub_140DE3350(void*, CSimObject* self)
{
    sub_140DE3350_Real(self);
}

static DECOMP_NOINLINE void sub_140DE34A0(void*, CSimObject* self)
{
    sub_140DE34A0_Real(self);
}
extern "C" void sub_140FD2D00(CSimObject* self);
extern "C" void sub_140FD3700(CSimObject* self);
static DECOMP_NOINLINE bool sub_140FD3950(CSimObject* self)
{
    return self->m_b1050 != 0 && self->m_nCount != 0 && self->m_nB1C != 1 && self->m_nE50 <= 0;
}
extern "C" void sub_140FD3AA0(CSimObject* self);
extern "C" bool sub_141029730(void* sub, float dt);
extern "C" void sub_14102B720(void* sub, int idx, void* pt);

// @decomp va=0x140fd2a40 symbol=Func_140FD2A40 status=cleaned name=sub_140fd2a40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Func_140FD2A40(CSimObject* self)
{
    if (!self->m_bActive || !self->m_nEnabled)
    {
        sub_140B73330(self->m_sub328, g_Global_167215060, g_Global_167215060);
        return false;
    }

    bool ok;
    if (sub_140FD3950(self) && self->m_flTimer >= 0.0f &&
        (5.0f >= self->m_flTimer || (g_Global_14D4EC368->m_flCurTime - self->m_flTimer) >= 5.0f))
    {
        ok = false;
        for (int i = 0; i < self->m_nCount; ++i)
            sub_14102B720(self->m_subB10, i, &self->m_pPoints[i]);
        self->m_nZeroE58 = 0;
    }
    else
    {
        sub_140FD3700(self);
        ok = sub_141029730(self->m_subB10, g_Global_14D4EC368->m_flFrameTime);
    }

    sub_140FD3AA0(self);
    sub_140FD2D00(self);
    if (ok)
        sub_140DE3350(nullptr, self);
    else
        sub_140DE34A0(nullptr, self);
    return ok;
}
