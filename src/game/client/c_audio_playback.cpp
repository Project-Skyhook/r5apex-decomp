// @decomp-ltcg
#include "tier0/platform.h"
#include "tier1/stricmp.h"

namespace
{
struct Binding
{
    const char* text;
    byte reserved[16];
    size_t length;
};
extern "C" Binding g_Bindings_1647348C0[];
extern "C" u32 g_BindCount_16859ACB0;
extern "C" {
static DECOMP_NOINLINE int Compare_140466D30(const char* a, const char* b)
{
    return V_stricmp_Unrolled(a, b);
}
}
}

// @decomp va=0x140786ab0 symbol=FindBinding_140786AB0 status=cleaned name=FindBinding subsys=client_entities
extern "C" DECOMP_NOINLINE bool FindBinding_140786AB0(const char* name, s32* outBit)
{
    if (!*name)
        return false;
    bool toggle;
    if (*name == '+' || *name == '-')
    {
        toggle = true;
        ++name;
    }
    else
        toggle = false;
    for (u32 i = 0; i < g_BindCount_16859ACB0; ++i)
    {
        const Binding& entry = g_Bindings_1647348C0[i];
        const char* text = "";
        if (entry.length)
            text = entry.text;
        if (toggle)
        {
            if (*text != '+')
                continue;
            ++text;
        }
        if (!Compare_140466D30(text, name))
        {
            if (outBit)
                *outBit = i;
            return true;
        }
    }
    return false;
}


namespace
{
struct AudioSysVtbl
{
    u8 m_pad00[0x6A0];
    bool (*IsReady)(void* self);
};

struct AudioSys
{
    AudioSysVtbl* vtbl;
};

struct SndOutVtbl
{
    u8 m_pad00[0x2B8];
    bool (*Check)(void* self, const char* arg);
};

struct SndOut
{
    SndOutVtbl* vtbl;
};

extern "C" s32 g_n7A1Count_1647B5698;
extern "C" u8** g_pp7A1List_1647B5680;
extern "C" AudioSys* g_pAudioSys_14D40B360;
extern "C" SndOut* g_pSndOut_14D4109E8;
}

// @decomp va=0x1407a1770 symbol=Audio7A1_CanPlay_1407A1770 status=cleaned name=CanPlayAudio subsys=client_entities
extern "C" DECOMP_NOINLINE bool Audio7A1_CanPlay_1407A1770(const char* arg)
{
    if (g_n7A1Count_1647B5698 <= 0)
        return false;
    u8* item = g_pp7A1List_1647B5680[g_n7A1Count_1647B5698 - 1];
    if (!item[0x3D1])
        return false;
    s32 bit = 0;
    if (arg)
    {
        if (FindBinding_140786AB0(arg, &bit) && (*reinterpret_cast<u32*>(item + 0x3D4) & (1u << bit)))
            return false;
    }
    if (g_pAudioSys_14D40B360 && g_pAudioSys_14D40B360->vtbl->IsReady(g_pAudioSys_14D40B360))
        return g_pSndOut_14D4109E8->vtbl->Check(g_pSndOut_14D4109E8, arg);
    return false;
}
