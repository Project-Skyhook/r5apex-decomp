// @decomp-ltcg
// Client entities: bone accessors, lock-free ring queues, effect flags, callback registration,
// entity list lookups, Squirrel boolean setters, bitstream writers, and resource cost checks.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW1bClientEntities
{

struct CGlobalVarsBase
{
    u8 m_pad00[0x10];
    u32 m_flCurTimeBits; // +0x10
};

struct AllocBlock
{
    u8 m_pad00[0x08];
    u8* m_pBase;   // +0x08
    u32 m_nOffset; // +0x10
};

struct SQVM_Shared
{
    u8 m_pad00[0x4428];
    void* m_pStack;  // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nError;    // +0x4438
};

struct SQVM
{
    u8 m_pad00[0x58];
    u8* m_pArgs;            // +0x58
    SQVM_Shared* m_pShared; // +0x60
};

struct BitWriter
{
    u8* m_pBuf;      // +0x00
    u32 m_pad08;
    s32 m_nMaxBits;  // +0x0c
    s32 m_nCurBit;   // +0x10
    u8 m_bOverflow;  // +0x14
};

extern "C"
{
    extern CGlobalVarsBase* g_pGlobals_14171F448;
    extern u8* g_pEntFlags_141720698;
    extern s32 g_RingWrite_142313778;
    extern s32 g_RingCommit_142313774;
    extern u32 g_RingBuf_142303770[];
    extern s32 g_AllocCur_1635A7310;
    extern s64 g_AllocPeak_1635A7318;
    extern s32 g_ListCount_16447CB30;
    extern u8** g_pListItems_16447CB18;
    extern u8 g_ScriptFlagA_14D4108BD;
    extern u8 g_ScriptFlagB_14D4108BC;
    extern u8 g_ScriptFlagC_14D4108BE;

    float GetBoneFloatImpl_1401D6100(void* hdr, s32 idx, u8* out);
    AllocBlock* AllocBlock_1403DE660(void* pool, s32 size, s32 align);
    void PoolInit_14026AA50();
    void CallbackFn_140649D10();
    void Script_SetError_141055B50(void* stack, SQVM* v);
    void BitWriter_WriteBits_14046D090(BitWriter* bw, u32 val, s32 numBits);
    bool CheckResourceValid_14084BE90(u8* self);
}

static __forceinline s32 CheckVMReturn(SQVM* v, s32 ret)
{
    SQVM_Shared* sh = v->m_pShared;
    if (sh->m_nError == 0)
        return ret;
    Script_SetError_141055B50(sh->m_pStack, v);
    return -1;
}

} // namespace AgW1bClientEntities

using namespace AgW1bClientEntities;

// @decomp va=0x1405f9cf0 symbol=GetBoneFloat_1405F9CF0 status=cleaned name=sub_1405f9cf0 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetBoneFloat_1405F9CF0(u8* self, u8* hdr, s32 idx)
{
    if (!hdr)
        return 0.1f;
    u8* ext = *reinterpret_cast<u8**>(hdr + 0x10);
    s32 count = (!ext) ? *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(hdr + 0x08) + 0xc0) : *reinterpret_cast<s32*>(ext + 0x20);
    if (idx >= count || idx < 0)
        return 0.1f;
    return GetBoneFloatImpl_1401D6100(hdr, idx, self + 0xf34);
}

// @decomp va=0x1405fb4c0 symbol=C_BoneFollower_vfunc223_1405FB4C0 status=cleaned name=C_BoneFollower::vfunc_223 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_BoneFollower_vfunc223_1405FB4C0(u8* self)
{
    if (!self[0x55])
    {
        self[0x55] = 1;
        s32 idx = _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&g_RingWrite_142313778), 1);
        g_RingBuf_142303770[idx & 0x3fff] = *reinterpret_cast<u32*>(self + 0x08);
        do
        {
            _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&g_RingCommit_142313774), idx + 1, idx);
        } while (static_cast<u32>(idx) >= static_cast<u32>(g_RingCommit_142313774));
    }
}

// @decomp va=0x140617040 symbol=Shared_VFunc_617040_140617040 status=cleaned name=shared_vfunc_617040 subsys=client_entities
extern "C" DECOMP_NOINLINE void Shared_VFunc_617040_140617040(u8* self)
{
    *reinterpret_cast<u32*>(self + 0x7ac) = g_pGlobals_14171F448->m_flCurTimeBits;
    s32 idx = *reinterpret_cast<s32*>(self + 0x4d8);
    if ((*reinterpret_cast<u32*>(g_pEntFlags_141720698 + static_cast<s64>(idx) * 4 + 0x40) & 0x100u) == 0 &&
        *reinterpret_cast<u32*>(self + 0x3ec) != 0x100u)
    {
        *reinterpret_cast<u32*>(self + 0x3ec) = 0x100u;
        typedef void (*NotifyFn)(u8*);
        (*reinterpret_cast<NotifyFn*>(*reinterpret_cast<u8**>(self) + 0x328))(self);
    }
}

// @decomp va=0x140649d20 symbol=RegisterCallback_140649D20 status=cleaned name=sub_140649d20 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterCallback_140649D20()
{
    AllocBlock* b = AllocBlock_1403DE660(reinterpret_cast<void*>(&PoolInit_14026AA50), 8, 7);
    *reinterpret_cast<void**>(b->m_pBase + b->m_nOffset) = reinterpret_cast<void*>(&CallbackFn_140649D10);
    s32 cur = g_AllocCur_1635A7310 + 8;
    s64 delta = static_cast<s64>(static_cast<u32>(cur)) - static_cast<s64>(static_cast<u32>(g_AllocPeak_1635A7318));
    g_AllocCur_1635A7310 = cur;
    _InterlockedExchangeAdd64(&g_AllocPeak_1635A7318, delta);
}

// @decomp va=0x1407886a0 symbol=FindAndCall718_1407886A0 status=cleaned name=sub_1407886a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* FindAndCall718_1407886A0(s32 id)
{
    for (s32 i = 0; i < g_ListCount_16447CB30; ++i)
    {
        u8* p = g_pListItems_16447CB18[i];
        if (*reinterpret_cast<s32*>(p + 0xa14) == id)
        {
            u8* target = g_pListItems_16447CB18[i];
            if (!target)
                return nullptr;
            typedef void* (*Fn)(u8*);
            return (*reinterpret_cast<Fn*>(*reinterpret_cast<u8**>(target) + 0x718))(target);
        }
    }
    return nullptr;
}

// @decomp va=0x1407a8280 symbol=SQ_SetFlagA_1407A8280 status=cleaned name=sub_1407a8280 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_SetFlagA_1407A8280(SQVM* v)
{
    g_ScriptFlagA_14D4108BD = (*reinterpret_cast<s32*>(v->m_pArgs + 0x18) != 0);
    return CheckVMReturn(v, 0);
}

// @decomp va=0x1407aedf0 symbol=SQ_SetFlagB_1407AEDF0 status=cleaned name=sub_1407aedf0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_SetFlagB_1407AEDF0(SQVM* v)
{
    g_ScriptFlagB_14D4108BC = (*reinterpret_cast<s32*>(v->m_pArgs + 0x18) != 0);
    return CheckVMReturn(v, 0);
}

// @decomp va=0x1407b1390 symbol=SQ_SetFlagC_1407B1390 status=cleaned name=sub_1407b1390 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_SetFlagC_1407B1390(SQVM* v)
{
    g_ScriptFlagC_14D4108BE = (*reinterpret_cast<s32*>(v->m_pArgs + 0x18) != 0);
    return CheckVMReturn(v, 0);
}

// @decomp va=0x1408a61f0 symbol=BitWriter_WriteOptBits_1408A61F0 status=cleaned name=sub_1408a61f0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool BitWriter_WriteOptBits_1408A61F0(BitWriter* bw, s32, u32 a, u32 b, s32 numBits)
{
    s32 cur = bw->m_nCurBit;
    s32 maxB = bw->m_nMaxBits;
    s32 nxt = cur + 1;
    if (a != b)
    {
        if (nxt > maxB)
            bw->m_bOverflow = 1;
        else if (!bw->m_bOverflow)
        {
            bw->m_pBuf[cur >> 3] |= static_cast<u8>(1u << (cur & 7));
            ++bw->m_nCurBit;
        }
        BitWriter_WriteBits_14046D090(bw, b, numBits);
        return true;
    }
    if (nxt > maxB)
    {
        bw->m_bOverflow = 1;
        return false;
    }
    if (!bw->m_bOverflow)
    {
        bw->m_pBuf[cur >> 3] &= static_cast<u8>(~(1u << (cur & 7)));
        ++bw->m_nCurBit;
    }
    return false;
}

// @decomp va=0x1408af970 symbol=Resource_ConsumeCost_1408AF970 status=cleaned name=sub_1408af970 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Resource_ConsumeCost_1408AF970(u8* self, s32* pAmount)
{
    s32 cost = *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(self + 0x60) + 0x408);
    if (cost < 0)
    {
        *pAmount = 0;
        return false;
    }
    if (!CheckResourceValid_14084BE90(self))
    {
        *pAmount = 0;
        return false;
    }
    if (cost > *pAmount)
    {
        *pAmount = 0;
        return false;
    }
    *pAmount -= cost;
    return true;
}

// @decomp va=0x1408cc0d0 symbol=FindAndCall728_1408CC0D0 status=cleaned name=sub_1408cc0d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* FindAndCall728_1408CC0D0(s32 id)
{
    u8* target = nullptr;
    for (s32 i = 0; i < g_ListCount_16447CB30; ++i)
    {
        u8* p = g_pListItems_16447CB18[i];
        if (*reinterpret_cast<s32*>(p + 0xa14) == id)
        {
            target = g_pListItems_16447CB18[i];
            break;
        }
    }
    typedef void* (*Fn)(u8*);
    return (*reinterpret_cast<Fn*>(*reinterpret_cast<u8**>(target) + 0x728))(target);
}
