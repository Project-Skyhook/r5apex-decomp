// Source Engine: Client audio volume synchronization and input deadzone scale lookup.
#include "tier0/platform.h"

struct PhysConVar
{
    u8 pad00[0x68];
    float fValue; // +0x68
    s32 iValue;   // +0x6c
};

// ---- 0x1405beb30: Phys_SyncAudioVolumes ----
struct GlobalVarsState
{
    u8 pad00[0x3c];
    s32 state; // +0x3c
};

struct VoiceIfaceVtbl
{
    u8 pad00[0x9a0];
    bool (*IsMuted)(void*);
};

struct VoiceIface
{
    VoiceIfaceVtbl* vtbl;
};

struct AudioSysVtbl
{
    u8 pad00[0xf0];
    void (*SetVoiceVolume)(void*, s32);
};

struct AudioSys
{
    AudioSysVtbl* vtbl;
};

extern VoiceIface* g_pVoiceIface;    // 0x14d415040
extern PhysConVar* g_cvVoiceToggle;  // 0x141f25098
extern PhysConVar* g_cvVoiceAlways;  // 0x141f2fd48
extern PhysConVar* g_cvVoiceMute;    // 0x141f23ba8
extern PhysConVar* g_cvVoiceVol;     // 0x1422b6ce8
extern AudioSys* g_pAudioSys;        // 0x14d4dcf90
extern PhysConVar* g_cvLobbyMusic;   // 0x141f260f8
extern GlobalVarsState* g_pGlobals;  // 0x14171f448
extern PhysConVar* g_cvGameMusicA;   // 0x141f26f58
extern PhysConVar* g_cvGameMusicB;   // 0x141f29708
extern PhysConVar* g_cvDialogueA;    // 0x141f26818
extern PhysConVar* g_cvDialogueB;    // 0x141f268b8
extern PhysConVar* g_cvSfxA;         // 0x1422b6a88
extern PhysConVar* g_cvSfxB;         // 0x141f10c48

extern "C" void Audio_SetFloatParam(const char* name, float val); // 0x14095b8d0

// @decomp va=0x1405beb30 symbol=Phys_SyncAudioVolumes status=cleaned name=sub_1405beb30 subsys=physics
extern "C" DECOMP_NOINLINE void Phys_SyncAudioVolumes()
{
    bool muted = g_pVoiceIface->vtbl->IsMuted(g_pVoiceIface);
    bool toggle = (g_cvVoiceToggle->iValue != 0);
    bool active = (((toggle ^ muted) | (g_cvVoiceAlways->iValue != 0)) & (g_cvVoiceMute->iValue == 0));
    float voiceVol = (active ? g_cvVoiceVol->fValue : 0.0f) * 100.0f;
    if (g_pAudioSys)
        g_pAudioSys->vtbl->SetVoiceVolume(g_pAudioSys, (s32)voiceVol);
    Audio_SetFloatParam("VoiceCommVolume", voiceVol);
    Audio_SetFloatParam("LobbyMusicVolume", g_cvLobbyMusic->fValue * 100.0f);

    bool inGame;
    PhysConVar* musicVar;
    if (g_pGlobals && g_pGlobals->state == 3)
    {
        musicVar = g_cvGameMusicA;
        inGame = true;
    }
    else
    {
        musicVar = g_cvGameMusicB;
        inGame = false;
    }
    Audio_SetFloatParam("GameMusicVolume", musicVar->fValue * 100.0f);
    Audio_SetFloatParam("DialogueVolume", (inGame ? g_cvDialogueA->fValue : g_cvDialogueB->fValue) * 100.0f);
    Audio_SetFloatParam("SfxVolume", (inGame ? g_cvSfxA->fValue : g_cvSfxB->fValue) * 100.0f);
}

// ---- 0x1405acfa0: Phys_GetScaleFactor ----
struct InputModeObjVtbl
{
    u8 pad00[0x78];
    s32 (*GetMode)(void*);
};

struct InputModeObj
{
    InputModeObjVtbl* vtbl;
};

extern PhysConVar* g_cvDeadzoneToggle; // 0x141f28cd8
extern PhysConVar* g_cvDeadzoneCustom; // 0x141f2e5d8
extern PhysConVar* g_cvDeadzoneLook;   // 0x141f28b98
extern PhysConVar* g_cvDeadzoneMove;   // 0x141f214a8
extern InputModeObj* g_pInputMode;     // 0x14d413e30

// @decomp va=0x1405acfa0 symbol=Phys_GetScaleFactor status=cleaned name=sub_1405acfa0 subsys=physics
extern "C" DECOMP_NOINLINE float Phys_GetScaleFactor(s32 mode)
{
    s32 preset;
    if (mode == 0)
    {
        if (g_cvDeadzoneToggle->iValue != 0)
            return g_cvDeadzoneCustom->fValue;
        preset = g_cvDeadzoneLook->iValue;
    }
    else
    {
        preset = g_cvDeadzoneMove->iValue;
    }

    s32 dev = g_pInputMode->vtbl->GetMode(g_pInputMode);
    if (dev == 3)
    {
        switch (preset)
        {
        case 0: return !mode ? 0.0f : 0.05f;
        case 2: return !mode ? 0.2f : 0.24f;
        default: return !mode ? 0.075f : 0.15f;
        }
    }
    else if (dev == 1)
    {
        switch (preset)
        {
        case 0: return !mode ? 0.0f : 0.1f;
        case 2: return !mode ? 0.25f : 0.26f;
        default: return !mode ? 0.23f : 0.24f;
        }
    }
    else
    {
        switch (preset)
        {
        case 0: return !mode ? 0.0f : 0.05f;
        case 2: return !mode ? 0.2f : 0.24f;
        default: return !mode ? 0.075f : 0.15f;
        }
    }
}
