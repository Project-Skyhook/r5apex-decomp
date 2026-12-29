// @decomp-ltcg
// HUD script binding: EmitSoundOnEntityForLocalPlayerWithSeek.
#include "tier0/platform.h"

namespace
{
struct EntityObj
{
    void** vtbl;
    u8     pad_008[0x30];
    u32    m_nEntIndex; // +0x38
};

struct SoundParams
{
    u8    pad_00[0x04];
    s32   m_nMode;     // +0x04
    u32   m_nArg0;     // +0x08
    u8    pad_0C[0x04];
    float m_flSeek;    // +0x10
    u8    pad_14[0x0C];
    u32   m_nEntIndex; // +0x20
};

extern "C"
{
    extern SoundParams g_SoundParams_1655B9640;

    void        DevWarning_8ddb70(const char* fmt, ...);
    const char* Entity_GetDebugName_1407DC230(EntityObj* ent);
    u64         Sound_Dispatch_140956660(u16 arg);
}

static volatile u64 g_soundNameHash_w5i;

static DECOMP_NOINLINE void Sound_SetName_14095B480(const char* name)
{
    u64 h = 0;
    while (*name)
        h = h * 31 + static_cast<u8>(*name++);
    g_soundNameHash_w5i = h;
}
} // namespace

extern "C" __declspec(dllexport) void _ag_w5i_keep_snd_name(const char* name)
{
    Sound_SetName_14095B480(name);
}

// @decomp va=0x1409a7600 size=139 symbol=EmitSoundOnEntityForLocalPlayerWithSeek status=cleaned name=EmitSoundOnEntityForLocalPlayerWithSeek subsys=hud_and_rui
extern "C" u64 EmitSoundOnEntityForLocalPlayerWithSeek(EntityObj* ent, const char* soundName, float seek)
{
    if (soundName[0] == '\0')
    {
        if (ent)
        {
            DevWarning_8ddb70(
                "%s: Sound name was empty string! Associated entity debugName is '%s'\n",
                "EmitSoundOnEntityForLocalPlayerWithSeek",
                Entity_GetDebugName_1407DC230(ent));
        }
        else
        {
            DevWarning_8ddb70("%s: Sound name was empty string!\n", "EmitSoundOnEntityForLocalPlayerWithSeek");
        }
        return 0x11cb22cb33cb4402ULL;
    }
    *reinterpret_cast<volatile s32*>(&g_SoundParams_1655B9640.m_nMode) = 3;
    g_SoundParams_1655B9640.m_nEntIndex = ent->m_nEntIndex;
    Sound_SetName_14095B480(soundName);
    g_SoundParams_1655B9640.m_flSeek = seek;
    return Sound_Dispatch_140956660(1);
}
