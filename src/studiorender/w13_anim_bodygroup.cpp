// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace BodyGroupAccess
{

struct BodyModelEntry
{
    u8  pad00[0x40];
    s32 m_nNameOff;          // +0x40
    u8  pad44[0x04];
    s32 m_nNumMeshes;        // +0x48
    u8  pad4C[0x3C];
};
static_assert(sizeof(BodyModelEntry) == 0x88, "BodyModelEntry");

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
    extern bool CheckBodyGroupIdx_1407CA9F0(ModelWrapBG* wrap, s32 group, s32 idx);
    extern void SetBodyGroup_1407CAC60(BodyGroupEnt* self, s32 group, s32 val);
    extern s32 FindBodyPart_140B41B90(ModelWrapBG* wrap, s32 group, const char* name);
    extern const char* GetEntClassname_1407DC230(void* self);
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

static FORCEINLINE bool CheckClientAnim(BodyGroupEnt* self)
{
    if (!self)
    {
        Warning_1408DDB70("IsClientOnly called on a null entity.\n");
        return false;
    }
    return self->m_bReady520 != 0;
}

} // namespace BodyGroupAccess

// Validates client entity state and bodygroup index/value before updating the entity's bodygroup.
// @decomp va=0x1407cad00 symbol=C_BaseAnimating_SetBodyGroupChecked status=cleaned name=C_BaseAnimating::SetBodyGroupChecked subsys=animation
extern "C" void C_BaseAnimating_SetBodyGroupChecked(BodyGroupAccess::BodyGroupEnt* self, s32 group, s32 val)
{
    using namespace BodyGroupAccess;
    if (!CheckClientAnim(self))
    {
        Warning_1408DDB70("Client trying to change server entity - C_BaseAnimating::ScriptSetBodygroup( %d, %d ) on %s.\n", group, val, GetEntClassname_1407DC230(self));
        return;
    }
    ModelWrapBG* wrap = EnsureModel(self);
    if (group >= 0 && group < wrap->m_pStudio->m_nNumBodyParts)
    {
        if (CheckBodyGroupIdx_1407CA9F0(wrap, group, val))
            SetBodyGroup_1407CAC60(self, group, val);
        return;
    }
    Warning_1408DDB70("Body group index must be in [0, %i)", wrap->m_pStudio->m_nNumBodyParts);
}

// Looks up a body part model by name within the given bodygroup and applies it if valid.
// @decomp va=0x1407cadf0 symbol=C_BaseAnimating_SetBodyGroupByName status=cleaned name=C_BaseAnimating::SetBodyGroupByName subsys=animation
extern "C" void C_BaseAnimating_SetBodyGroupByName(BodyGroupAccess::BodyGroupEnt* self, s32 group, const char* name)
{
    using namespace BodyGroupAccess;
    if (!CheckClientAnim(self))
    {
        Warning_1408DDB70("Client trying to change server entity - C_BaseAnimating::ScriptSetBodygroup( %d, \"%s\" ) on %s.\n", group, name, GetEntClassname_1407DC230(self));
        return;
    }
    ModelWrapBG* wrap = EnsureModel(self);
    if (group >= 0 && group < wrap->m_pStudio->m_nNumBodyParts)
    {
        StudioHdrBG* hdr = wrap->m_pStudio;
        s32 idx = FindBodyPart_140B41B90(wrap, group, name);
        if (idx < 0)
        {
            BodyGroupInfo* part = reinterpret_cast<BodyGroupInfo*>(
                reinterpret_cast<u8*>(hdr) + hdr->m_nBodyPartIndex) + group;
            Warning_1408DDB70("Body part \"%s\" does not exist in bodygroup %i (\"%s\")",
                name, group, reinterpret_cast<const char*>(part) + part->m_nNameOff);
            return;
        }
        SetBodyGroup_1407CAC60(self, group, idx);
        return;
    }
    Warning_1408DDB70("Body group index must be in [0, %i)", wrap->m_pStudio->m_nNumBodyParts);
}
