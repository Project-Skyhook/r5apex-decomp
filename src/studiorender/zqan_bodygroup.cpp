// Animation: retrieves a body group value with bounds checking.
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace
{

struct BodyGroupInfo
{
    s32 m_nNameOff;          // +0x00
    s32 m_nNumModels;        // +0x04
    s32 m_nBase;             // +0x08
    s32 m_nModelIdxOff;      // +0x0C
};

struct StudioHdrBG
{
    u8  pad00[0xEC];
    s32 m_nNumBodyParts;     // +0xEC
    s32 m_nBodyPartIndex;    // +0xF0
};

struct ModelWrapBG
{
    u8           pad00[0x08];
    StudioHdrBG* m_pStudio;  // +0x08
};

struct BodyGroupEnt
{
    u8           pad000[0x10];
    u8           m_iface10[0x510];
    u8           m_bReady520; // +0x520
    u8           pad521[0x92F];
    s32          m_nBody;     // +0xE50
    u8           padE54[0x28C];
    ModelWrapBG* m_pWrap;     // +0x10E0
};

extern "C"
{
    extern void Warning_1408DDB70(const char* fmt, ...);
    extern void InitModel_1407CA870(void* self);
}

static FORCEINLINE ModelWrapBG* EnsureModel(BodyGroupEnt* self)
{
    if (!self->m_pWrap)
    {
        using GetMdlFn = void* (*)(void*);
        void* pIface = &self->m_iface10;
        if ((*reinterpret_cast<GetMdlFn**>(pIface))[0x58 / 8](pIface))
            InitModel_1407CA870(self);
    }
    return self->m_pWrap;
}

}

// @decomp va=0x1407cafb0 symbol=Anim_GetBodyGroup_1407CAFB0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE int Anim_GetBodyGroup_1407CAFB0(BodyGroupEnt* self, int group)
{
    ModelWrapBG* wrap = EnsureModel(self);
    if (group >= 0 && group < wrap->m_pStudio->m_nNumBodyParts)
    {
        StudioHdrBG* header = wrap->m_pStudio;
        auto* groups = reinterpret_cast<BodyGroupInfo*>(reinterpret_cast<u8*>(header) + header->m_nBodyPartIndex);
        const auto& part = groups[group];
        int result;
        if (part.m_nNumModels <= 1)
            result = 0;
        else
            result = (self->m_nBody / part.m_nBase) % part.m_nNumModels;
        return result;
    }
    Warning_1408DDB70("Body group index must be in [0, %i)", wrap->m_pStudio->m_nNumBodyParts);
    return -1;
}


