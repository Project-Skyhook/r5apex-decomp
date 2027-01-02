#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
// @decomp-ltcg
// The server AI gesture controller starts an animation gesture on the owning actor.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

struct CGlobalVarsBase
{
    u8 pad_00[0x10];
    float m_flCurTime;
    u8 pad_14[0x78 - 0x14];
    u16* m_pEdictFlags;
};

struct IModelInfo
{
    virtual void Unused0() = 0;
    virtual void* GetStudioHdr(s32 modelIndex) = 0;
};

struct CAnimationLayer
{
    u8 m_nActive;
    u8 pad_01[3];
    u32 m_fFlags;
    u8 pad_08[0x18 - 0x08];
    s32 m_nPrevSequence;
    s32 m_nUnk1C;
    float m_flStartTime;
    u8 pad_24[0x30 - 0x24];
};
static_assert(sizeof(CAnimationLayer) == 0x30, "CAnimationLayer size");

extern "C" IModelInfo* g_Global_14D4EC360;
extern "C" CGlobalVarsBase* g_Global_14D4EC368;

static DECOMP_NOINLINE u8* StudioHdr_GetAnimDesc_1401D1F80(u8* hdr, s32 seq)
{
    u8* virtualModel = *reinterpret_cast<u8**>(hdr + 16);
    if (!virtualModel)
    {
        u8* model = *reinterpret_cast<u8**>(hdr + 8);
        const int index = u32(seq) < *reinterpret_cast<u32*>(model + 0xc0) ? seq : 0;
        return model + *reinterpret_cast<s32*>(model + 0xc4) + s64(index) * 0xd0;
    }
    auto* anims = *reinterpret_cast<u8**>(virtualModel + 8);
    return *reinterpret_cast<u8**>(anims + s64(seq) * 24 + 8);
}
extern "C" void sub_140B425A0(CAnimationLayer* pLayer, s32 seq);
extern "C" void sub_140B43930(u8* ent, s32 slot, float val);
extern "C" void sub_140B439C0(u8* ent, s32 slot);
extern "C" void sub_140B43AD0(u8* ent, s32 slot, float val);
extern "C" void sub_140B43B40(u8* ent, s32 slot, s32 order);
extern "C" void sub_140B43BF0(u8* ent, s32 slot, float rate);
extern "C" void sub_140B43DC0(u8* ent, s32 slot, float blendIn);
extern "C" void sub_140B43E30(u8* ent, s32 slot, float blendOut);
extern "C" void sub_140B4F170(u8* ent);
extern "C" void sub_140B5DFD0(u8* ent, s32 flags);
extern "C" float sub_140CC5940(u8* ent, u8* pStudioHdr, s32 seq);

static FORCEINLINE void NetworkStateChanged(u8* pEnt)
{
    s16 idx = *reinterpret_cast<const s16*>(pEnt + 0x58);
    if (idx != -1)
        _InterlockedOr16(reinterpret_cast<volatile short*>(g_Global_14D4EC368->m_pEdictFlags + idx + 0x20), 0x200);
}

static FORCEINLINE u8* GetStudioHdr(u8* ent)
{
    if (!PointerOps::ThroughSimd(*reinterpret_cast<u8**>(ent + 0xFD8)) &&
        g_Global_14D4EC360->GetStudioHdr(*reinterpret_cast<const s16*>(ent + 0xDE)))
    {
        sub_140B4F170(ent);
    }
    u8* hdr = *reinterpret_cast<u8**>(ent + 0xFD8);
    if (!hdr || !*reinterpret_cast<u8**>(hdr + 8))
        return nullptr;
    return hdr;
}

static FORCEINLINE CAnimationLayer* GetOverlay(u8* ent, s32 slot)
{
    CAnimationLayer* layers = reinterpret_cast<CAnimationLayer*>(ent + 0x11F8);
    NetworkStateChanged(reinterpret_cast<u8*>(reinterpret_cast<uintp>(layers) - 0x11F8));
    return &layers[slot];
}

// @decomp va=0x140f7b9c0 symbol=GestureManager_Start_140F7B9C0 status=cleaned name=GestureManager::Start subsys=particles
extern "C" DECOMP_NOINLINE void GestureManager_Start_140F7B9C0(
    u8* self,
    s32 slot,
    s32 seq,
    float blendIn,
    float blendOut,
    bool autoKill,
    float duration)
{
    if (seq < 0)
        return;

    float rate = 1.0f;
    if (duration > 0.0f)
    {
        u8* ent = *reinterpret_cast<u8**>(self + 0x1C0);
        u8* hdr = GetStudioHdr(ent);
        rate = sub_140CC5940(ent, hdr, seq) / duration;
    }

    u8* hdr = GetStudioHdr(*reinterpret_cast<u8**>(self + 0x1C0));
    if (0.0f > blendIn)
    {
        blendIn = 0.0f;
        if (hdr)
            blendIn = *reinterpret_cast<const float*>(StudioHdr_GetAnimDesc_1401D1F80(hdr, seq) + 0x68);
    }
    if (0.0f > blendOut)
    {
        blendOut = 0.0f;
        if (hdr)
            blendOut = *reinterpret_cast<const float*>(StudioHdr_GetAnimDesc_1401D1F80(hdr, seq) + 0x6C);
    }

    s64 s = slot;
    *reinterpret_cast<s32*>(self + (12 * s + 0x150)) = slot;
    *reinterpret_cast<s32*>(self + (12 * s + 0x154)) = -1;
    self[12 * s + 0x158] = autoKill;

    s32 idx = (slot != -1) ? slot : 0;
    sub_140B425A0(GetOverlay(*reinterpret_cast<u8**>(self + 0x1C0), idx), seq);
    sub_140B43AD0(*reinterpret_cast<u8**>(self + 0x1C0), slot, 1.0f);
    sub_140B43BF0(*reinterpret_cast<u8**>(self + 0x1C0), slot, rate);
    sub_140B43930(*reinterpret_cast<u8**>(self + 0x1C0), slot, 0.0f);

    u8* ent = *reinterpret_cast<u8**>(self + 0x1C0);
    if (ent[0x13B5 + slot] != 1)
    {
        NetworkStateChanged(ent);
        ent[0x13B5 + slot] = 1;
        if (!IndexOps::ThroughSimd(ent[0xCFD]))
            sub_140B5DFD0(ent, 8);
    }

    sub_140B43DC0(*reinterpret_cast<u8**>(self + 0x1C0), slot, blendIn);
    sub_140B43E30(*reinterpret_cast<u8**>(self + 0x1C0), slot, blendOut);

    ent = *reinterpret_cast<u8**>(self + 0x1C0);
    NetworkStateChanged(ent);
    reinterpret_cast<CAnimationLayer*>(ent + 0x11F8)[idx].m_nPrevSequence = -1;

    ent = *reinterpret_cast<u8**>(self + 0x1C0);
    NetworkStateChanged(ent);
    reinterpret_cast<CAnimationLayer*>(ent + 0x11F8)[idx].m_nUnk1C = 0;

    ent = *reinterpret_cast<u8**>(self + 0x1C0);
    NetworkStateChanged(ent);
    reinterpret_cast<CAnimationLayer*>(ent + 0x11F8)[idx].m_nActive = 0;

    ent = *reinterpret_cast<u8**>(self + 0x1C0);
    CAnimationLayer* layers = reinterpret_cast<CAnimationLayer*>(ent + 0x11F8);
    const s16 edict = *reinterpret_cast<const s16*>(reinterpret_cast<u8*>(reinterpret_cast<uintp>(layers) - 0x11F8) + 0x58);
    float curTime = g_Global_14D4EC368->m_flCurTime;
    if (edict != -1)
    {
        _InterlockedOr16(reinterpret_cast<volatile short*>(g_Global_14D4EC368->m_pEdictFlags + edict + 0x20), 0x200);
        ent = *reinterpret_cast<u8**>(self + 0x1C0);
    }
    layers[idx].m_flStartTime = curTime;

    if (autoKill)
    {
        _WriteBarrier();
        NetworkStateChanged(ent);
        reinterpret_cast<CAnimationLayer*>(ent + 0x11F8)[idx].m_fFlags |= 2u;
        ent = *reinterpret_cast<u8**>(self + 0x1C0);
        NetworkStateChanged(ent);
        reinterpret_cast<CAnimationLayer*>(ent + 0x11F8)[idx].m_fFlags |= 8u;
    }
    else
    {
        NetworkStateChanged(ent);
        reinterpret_cast<CAnimationLayer*>(ent + 0x11F8)[idx].m_fFlags &= ~2u;
    }

    sub_140B439C0(*reinterpret_cast<u8**>(self + 0x1C0), slot);

    s32 order = 0;
    for (s32 i = 0; i < 9; ++i)
    {
        u8* eInput = *reinterpret_cast<u8**>(self + 0x1C0);
        u8* e = PointerOps::ThroughCarry(eInput);
        bool active = e[i + 0x13B5] != 0;
        sub_140B43B40(e, i, active ? order : 9);
        if (active)
            ++order;
    }
}
