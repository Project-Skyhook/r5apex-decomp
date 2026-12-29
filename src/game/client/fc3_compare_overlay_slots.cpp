// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct LayerData
{
    byte pad00[0x14];
    float f14[3];
    byte pad20[0x18];
    float f38[3];
    byte pad44[0x18];
    float f5c[3];
    byte pad68[0x3c];
    uint32 uA4[3];
    byte padB0[0x18];
    float fC8[3];
    byte padD4[0x18];
    uint32 uEC[3];
};

struct LayerArray
{
    byte pad00[0x88];
    byte* m_pData;
};

struct OverlayChange
{
    uint32 m_bChanged;
    byte pad[0x14];
};
static_assert(sizeof(OverlayChange) == 0x18, "OverlayChange size");

struct AnimOverlayOwner
{
    byte pad00[0xd8];
    LayerArray* m_pCurLayers;   // +0xd8
    LayerArray* m_pPrevLayers;  // +0xe0
    byte padE8[0x1218];
    int32 m_nLayerCount;        // +0x1300
    byte pad1304[0x18];
    OverlayChange m_changes[9]; // +0x131c
};

extern "C" void Overlay_OnChanged_1407D7E40(AnimOverlayOwner* self, uint32 mask);

static FORCEINLINE int DiffSlot(AnimOverlayOwner* self, int64 off, int lane)
{
    byte* prev = self->m_pPrevLayers->m_pData;
    byte* cur = self->m_pCurLayers->m_pData;
    int64 idx = off + lane * 4;
    uint32 flags = 0;

    if (*reinterpret_cast<uint32*>(cur + idx - 0x24) != *reinterpret_cast<uint32*>(prev + idx - 0x24) ||
        (*reinterpret_cast<float*>(cur + idx) == 0.0f) != (*reinterpret_cast<float*>(prev + idx) == 0.0f))
    {
        flags = 0x30;
    }

    if (*reinterpret_cast<float*>(cur + idx - 0xb4) != *reinterpret_cast<float*>(prev + idx - 0xb4) ||
        *reinterpret_cast<float*>(cur + idx - 0x90) != *reinterpret_cast<float*>(prev + idx - 0x90) ||
        *reinterpret_cast<float*>(cur + idx - 0x6c) != *reinterpret_cast<float*>(prev + idx - 0x6c))
    {
        flags |= 8;
    }

    if (*reinterpret_cast<uint32*>(cur + idx + 0x24) != *reinterpret_cast<uint32*>(prev + idx + 0x24))
        flags |= 0x10;

    return flags != 0;
}
}

// @decomp va=0x140602170 symbol=AnimOverlay_CheckChanges_140602170 status=cleaned name=sub_140602170 subsys=client_entities
extern "C" DECOMP_NOINLINE void AnimOverlay_CheckChanges_140602170(AnimOverlayOwner* self)
{
    int slot = 0;
    for (int64 off = 0xc8; off < 0xec; off += 0x0c)
    {
        self->m_changes[slot + 0].m_bChanged = DiffSlot(self, off, 0);
        self->m_changes[slot + 1].m_bChanged = DiffSlot(self, off, 1);
        self->m_changes[slot + 2].m_bChanged = DiffSlot(self, off, 2);
        slot += 3;
    }

    uint32 any = 0;
    for (int i = 0; i < self->m_nLayerCount; ++i)
    {
        uint32 c = self->m_changes[i].m_bChanged;
        if (c)
            any |= c;
    }
    if (any != 0)
        Overlay_OnChanged_1407D7E40(self, any);
}
