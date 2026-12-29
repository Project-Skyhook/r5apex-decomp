#include "tier0/platform.h"

struct ConBase { u8 pad[0x40]; };
struct IConVar {};
struct ConVar : ConBase, IConVar
{
    u8 pad2[0x28];
    float m_fValue;     // +0x68
    int m_nValue;       // +0x6c
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

struct CBIKMaterial
{
    u8 pad_00[0x30];
    void* hBink;        // +0x30
};

extern "C" CvarSystem* g_Global_14D40B348;
extern "C" ConVar g_Global_141F0A360;
extern "C" bool g_Global_1427D7D3F;

typedef void (__cdecl* BinkSetSpeakerVolumesFn)(void* bink, u32 track, int* speakers, int* volumes, u32 count);
extern "C" BinkSetSpeakerVolumesFn g_Global_141296FE8;

struct ConVarRef
{
    IConVar* m_pConVar;
    ConVar* m_pConVarState;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Global_14D40B348
            ? g_Global_14D40B348->methods[16](g_Global_14D40B348, name)
            : &g_Global_141F0A360;
        m_pConVar = found;
        if (!m_pConVar)
            m_pConVar = static_cast<IConVar*>(&g_Global_141F0A360);
        m_pConVarState = static_cast<ConVar*>(m_pConVar);
        if (m_pConVar == static_cast<IConVar*>(&g_Global_141F0A360) && (g_Global_14D40B348 || g_Global_1427D7D3F))
            g_Global_1427D7D3F = false;
    }

    int GetInt() const { return m_pConVarState->m_nValue; }
    float GetFloat() const { return m_pConVarState->m_fValue; }
};

struct SpeakerVolumes
{
    int speakers[4];
    int volumes[4];
};

// @decomp va=0x1402ad7a0 symbol=Func_1402AD7A0 status=cleaned name=CBIKMaterial::SetTracks subsys=engine_core
extern "C" DECOMP_NOINLINE void Func_1402AD7A0(CBIKMaterial* self)
{
    ConVarRef numSpeakersRef("sound_num_speakers");
    int numSpeakers = numSpeakersRef.GetInt();

    ConVarRef soundVolumeRef("sound_volume");
    int vol = (int)(soundVolumeRef.GetFloat() * 32768.0f);
    int halfVol = vol / 2;

    SpeakerVolumes sv;

    // Track 0: front left/right
    sv.speakers[0] = 0;
    sv.speakers[1] = 1;
    sv.volumes[0] = vol;
    sv.volumes[1] = vol;
    g_Global_141296FE8(self->hBink, 0, sv.speakers, sv.volumes, 2);

    // Track 1: center
    u32 count;
    if ((u32)numSpeakers > 2)
    {
        sv.speakers[0] = 2;
        sv.volumes[0] = vol;
        count = 1;
    }
    else
    {
        sv.speakers[0] = 0;
        sv.speakers[1] = 1;
        sv.volumes[0] = halfVol;
        sv.volumes[1] = halfVol;
        count = 2;
    }
    g_Global_141296FE8(self->hBink, 1, sv.speakers, sv.volumes, count);

    // Track 2: LFE
    sv.speakers[0] = 3;
    sv.volumes[0] = vol;
    g_Global_141296FE8(self->hBink, 2, sv.speakers, sv.volumes, 1);

    // Track 3: rear surround
    if ((u32)numSpeakers > 2)
    {
        sv.speakers[0] = 4;
        sv.speakers[1] = 5;
    }
    else
    {
        sv.speakers[0] = 0;
        sv.speakers[1] = 1;
    }
    sv.volumes[0] = vol;
    sv.volumes[1] = vol;
    g_Global_141296FE8(self->hBink, 3, sv.speakers, sv.volumes, 2);

    // Track 4: side surround
    if ((u32)numSpeakers > 6)
    {
        sv.speakers[0] = 6;
        sv.speakers[1] = 7;
        sv.volumes[0] = vol;
        sv.volumes[1] = vol;
        count = 2;
    }
    else
    {
        sv.speakers[0] = 0;
        sv.speakers[1] = 1;
        if ((u32)numSpeakers > 2)
        {
            sv.speakers[2] = 4;
            count = 4;
            sv.speakers[3] = 5;
            sv.volumes[0] = halfVol;
            sv.volumes[1] = halfVol;
            sv.volumes[2] = halfVol;
            sv.volumes[3] = halfVol;
        }
        else
        {
            count = 2;
            sv.volumes[0] = vol;
            sv.volumes[1] = vol;
        }
    }
    g_Global_141296FE8(self->hBink, 4, sv.speakers, sv.volumes, count);
}
