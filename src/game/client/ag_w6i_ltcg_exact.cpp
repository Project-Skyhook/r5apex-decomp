// @decomp-ltcg
// Exact client_entities LTCG vgui::URLButton flag setter (wave 6I).
#include "tier0/platform.h"

struct BtnFlags_925_w6il
{
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2 : 1;
    u16 b3 : 1;
};

struct BtnObj_925_w6il
{
    void* vtbl;
    u8 pad08[0x316];
    BtnFlags_925_w6il m_Flags;
};

// @decomp va=0x1409257a0 size=71 status=cleaned symbol=URLButton_vfunc_295
extern "C" DECOMP_NOINLINE void URLButton_vfunc_295(BtnObj_925_w6il* self, bool val)
{
    if (val != static_cast<bool>(self->m_Flags.b3))
    {
        u16* pf = reinterpret_cast<u16*>(&self->m_Flags);
        *pf = val ? (*pf | 8) : (*pf & ~8);
        (*reinterpret_cast<void (**)(BtnObj_925_w6il*, s32, s32)>(static_cast<u8*>(self->vtbl) + 0x240))(self, 0, 0);
    }
}
