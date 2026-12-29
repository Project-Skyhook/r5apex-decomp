// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- Merged from zqan_bodygroup.cpp ---
namespace src_m0 {
// Animation: retrieves a body group value with bounds checking.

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
} // namespace src_m0

// --- Merged from zqnt_playlayer.cpp ---
namespace src_m1 {
namespace
{
struct Animator;
struct Layer
{
    void* methods;
    Animator* owner;
    int index;
    int reserved;
};
struct Animator
{
    byte pad[0x10];
    struct Render
    {
        struct Methods
        {
            void* slots[11];
            void* (*GetModel)(Render*);
        }* methods;
    } render;
    byte pad2[0xc4 - 0x18];
    unsigned animationTime;
    byte padTime[0xee8 - 0xc8];
    bool suppress;
    byte pad3[0xf18 - 0xee9];
    unsigned startTime, previousTime;
    float rate;
    byte padStudio[0x10e0 - 0xf24];
    void* studio;
    byte padLayers[0x1308 - 0x10e8];
    Layer layers[9];
    int reserved;
    float lastCycle;
    byte pad4[0x1424 - 0x13e8];
    byte active[9];
    byte pad5[0x149c - 0x142d];
    int models[9], sequences[9];
    float weights[9];
    int order[9];
    float cycles[9], fadeIn[9], fadeOut[9], times[9];
    byte pad6[0x1a50 - 0x15bc];
    int parity;
    byte pad7[0x1ac1 - 0x1a54];
    bool overlay;
};
extern "C" void LockStudio_1407CA870(Animator*);
extern "C" unsigned SequenceFlags_140B416E0(void*, int);
extern "C" void SyncLayerCycle_1407C1020(Animator*, int);
extern "C" void RestartSequence_1407C4D20(Animator*, int);
extern "C" void FinishOverlay_1407E3320(Animator*, void*, int);
struct Globals { byte pad[16]; float time; };
extern "C" Globals* g_Globals_14171F448;
extern "C" bool g_UseOverlay_1423312E8;
extern "C" bool g_ResetOverlay_1423312F8;
extern "C" void Invalidate_1407D7E40(Animator*, int);
extern "C" void SetLayerSequence_1407C0F60(Animator*, int, int);
extern "C" void SetWeight_1407BFCF0(Layer*, float);
extern "C" void SetRate_1407C1120(Animator*, int, float);

static FORCEINLINE void Changed(Animator* owner, int flags = 8)
{
    if (!owner->suppress)
        Invalidate_1407D7E40(owner, flags);
}
}

// @decomp va=0x1407e3530 symbol=PlayLayerSequence_1407E3530 status=cleaned name=PlayLayerSequence subsys=animation
extern "C" DECOMP_NOINLINE void PlayLayerSequence_1407E3530(Animator* self, int sequence, float rate, void* context, int flags)
{
    if (!self->studio && self->render.methods->GetModel(&self->render))
        LockStudio_1407CA870(self);
    if (byte(SequenceFlags_140B416E0(self->studio, sequence) >> 2) & 1)
    {
        if (self->active[0] != 1)
        {
            self->active[0] = 1;
            Changed(self);
        }
        SetLayerSequence_1407C0F60(self, 0, sequence);
        SetRate_1407C1120(self, 0, rate);

        Layer* layer = reinterpret_cast<Layer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self->layers))));
        if (layer->owner->weights[layer->index] != 1.0f)
            SetWeight_1407BFCF0(layer, 1.0f);
        if (self->times[0] != 0.0f)
        {
            self->layers[0].owner->times[self->layers[0].index] = 0.0f;
            Changed(self->layers[0].owner);
        }
        int oldOrder = self->layers[0].owner->order[self->layers[0].index];
        if (oldOrder)
        {
            self->layers[0].owner->order[self->layers[0].index] = 0;
            if (oldOrder == 9)
                Invalidate_1407D7E40(self->layers[0].owner, 16);
        }
        float now = g_Globals_14171F448->time;
        if (self->layers[0].owner->cycles[self->layers[0].index] != now)
        {
            self->layers[0].owner->cycles[self->layers[0].index] = now;
            Changed(self->layers[0].owner);
        }
        SyncLayerCycle_1407C1020(self, 0);
        if (!g_UseOverlay_1423312E8 || g_ResetOverlay_1423312F8)
        {
            self->lastCycle = -1.0f;
            _ReadWriteBarrier();
            self->parity = (self->parity + 1) & 15;
        }
        FinishOverlay_1407E3320(self, context, flags);
    }
    else
    {
        self->overlay = false;
        if (g_UseOverlay_1423312E8)
        {
            if (self->active[0])
            {
                self->active[0] = false;
                Changed(self);
            }

            Layer* layer = reinterpret_cast<Layer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self->layers))));
            if (layer->owner->weights[layer->index] != 0.0f)
                SetWeight_1407BFCF0(layer, 0.0f);
            RestartSequence_1407C4D20(self, sequence);
            Globals* globals = g_Globals_14171F448;
            self->rate = rate;
            unsigned timeBits;
            memcpy(&timeBits, &globals->time, sizeof(timeBits));
            self->previousTime = self->animationTime;
            self->startTime = timeBits;
        }
    }
}
} // namespace src_m1
