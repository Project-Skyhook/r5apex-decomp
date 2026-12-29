// @decomp-ltcg
// HUD script binding: EmitSoundOnEntityForLocalPlayer.
#include "tier0/platform.h"

namespace AgNm1HudScript
{
struct EntityObj
{
    void** vtable;
    u8 pad_008[0x30];
    u32 m_nEntIndex; // +0x38
};

struct Vec3
{
    float x, y, z;
};

struct SoundParams
{
    u8 pad_00[0x04];
    s32 m_nMode;     // +0x04
    u32 m_nArg0;     // +0x08
    u8 pad_0C[0x04];
    float m_flSeek;  // +0x10
    u8 pad_14[0x0C];
    u32 m_nEntIndex; // +0x20
    Vec3 m_vPos;     // +0x24
};

extern "C"
{
    extern void Warning_1408ddb70(const char* fmt, ...);
    extern const char* Entity_GetDebugName_1407dc230(EntityObj* ent);
    extern void Sound_SetName_14095b480(const char* name);
    extern u64 Sound_Dispatch_140956660(u16 arg);
    extern SoundParams g_SoundParams;
}

// @decomp va=0x1409a7570 symbol=EmitSoundOnEntityForLocalPlayer status=cleaned name=EmitSoundOnEntityForLocalPlayer subsys=hud_and_rui
extern "C" u64 EmitSoundOnEntityForLocalPlayer(EntityObj* ent, const char* soundName)
{
    if (soundName[0] == '\0')
    {
        if (ent)
        {
            Warning_1408ddb70(
                "%s: Sound name was empty string! Associated entity debugName is '%s'\n",
                "EmitSoundOnEntityForLocalPlayer",
                Entity_GetDebugName_1407dc230(ent));
        }
        else
        {
            Warning_1408ddb70("%s: Sound name was empty string!\n", "EmitSoundOnEntityForLocalPlayer");
        }
        return 0x11cb22cb33cb4402ULL;
    }
    *reinterpret_cast<volatile s32*>(&g_SoundParams.m_nMode) = 3;
    g_SoundParams.m_nEntIndex = ent->m_nEntIndex;
    Sound_SetName_14095b480(soundName);
    return Sound_Dispatch_140956660(1);
}
} // namespace AgNm1HudScript
