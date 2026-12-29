#include "tier0/platform.h"

extern "C"
{
    void  BaseCall_1404C6FD0(void* self);
    void* GetOwner_1407D8850(void* p);
    s32   GetMode_14092B210(void* p);

    extern void* g_pSys_14D415020;
    extern u8    g_GlobalPanel_1422D0710[];
    extern void* g_pGameUI_14D4DCFE8;
}

namespace ClientSmallVguiLeaves
{

// @decomp va=0x1408b1960 symbol=?SendCmdIndex@ClientSmallVguiLeaves@@YAXH@Z status=cleaned name=SendCmdIndex subsys=client_entities
DECOMP_NOINLINE void SendCmdIndex(s32 idx)
{
    typedef void (*Fn)(void*, s32, s32);
    (*(Fn**)g_pSys_14D415020)[0x18 / 8](g_pSys_14D415020, 0, idx - 1);
}

// @decomp va=0x14092a260 symbol=?RepaintGlobal@ClientSmallVguiLeaves@@YAXPEAX@Z status=cleaned name=RepaintGlobal subsys=client_entities
DECOMP_NOINLINE void RepaintGlobal(void* self)
{
    BaseCall_1404C6FD0(self);
    typedef void (*Fn)(void*, s32);
    (*(Fn**)g_GlobalPanel_1422D0710)[0x240 / 8](g_GlobalPanel_1422D0710, 0);
}

// @decomp va=0x14090cc90 symbol=?GetParticleOwnerInfo@ClientSmallVguiLeaves@@YAPEAXPEAE@Z status=cleaned name=C_BaseParticleEntity::GetParticleOwnerInfo subsys=client_entities
DECOMP_NOINLINE void* GetParticleOwnerInfo(u8* self)
{
    void* o = GetOwner_1407D8850(self - 0xa00);
    typedef void* (*Fn)(void*);
    return (*(Fn**)o)[0x40 / 8](o);
}

// @decomp va=0x140926900 symbol=?NotifyImages@ClientSmallVguiLeaves@@YA_NPEAEH_N@Z status=cleaned name=NotifyImages subsys=client_entities
DECOMP_NOINLINE bool NotifyImages(u8* self, s32 arg, bool b)
{
    bool ret = false;
    void** arr = (void**)(self + 0x150);
    for (int i = 0; i < 2; ++i)
    {
        if (arr[i])
        {
            typedef bool (*Fn)(void*, s32, bool);
            if ((*(Fn**)arr[i])[0x18 / 8](arr[i], arg, b))
                ret = true;
        }
    }
    return ret;
}

// @decomp va=0x1408b29c0 symbol=?CheckFlag3A93@ClientSmallVguiLeaves@@YA_NPEAE@Z status=cleaned name=CheckFlag3A93 subsys=client_entities
DECOMP_NOINLINE bool CheckFlag3A93(u8* ent)
{
    typedef bool (*Fn)(u8*);
    if (ent && (*(Fn**)ent)[0x4b8 / 8](ent))
        return *(bool*)(ent + 0x3a93);
    return false;
}

// @decomp va=0x140924ff0 symbol=?IsLoadingProgressScreenShowing@ClientSmallVguiLeaves@@YA_NXZ status=cleaned name=CGameUI::IsLoadingProgressScreenShowing subsys=client_entities
DECOMP_NOINLINE bool IsLoadingProgressScreenShowing()
{
    if (g_pGameUI_14D4DCFE8 && GetMode_14092B210(g_pGameUI_14D4DCFE8) == 2)
        return true;
    return false;
}

} // namespace ClientSmallVguiLeaves
