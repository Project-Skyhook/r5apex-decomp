// @decomp-ltcg
// Client entity LTCG script binding, named value reader, and bitstream helpers.
#include "tier0/platform.h"

namespace AgW6kLtcgSq
{

struct CSQString
{
    u8 pad0[0x40];
    char m_szText[1];
};

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct CSQObject
{
    u32 m_nType;   // +0x00
    s32 m_nPad04;  // +0x04
    union
    {
        s64 m_nRaw64;
        s32 m_nInt;
        float m_flFloat;
        u64 m_uRaw;
        CSQString* m_pString;
        SQRefCounted* m_pRef;
    };             // +0x08
};

static_assert(sizeof(CSQObject) == 0x10, "CSQObject must be 0x10 bytes");

struct CSQSharedState
{
    u8 pad0[0x4428];
    void* m_pErrorHandler; // +0x4428
    u8 pad4430[0x08];
    s32 m_nErrorFlag;      // +0x4438
};

struct CSQVM
{
    u8 pad0[0x58];
    CSQObject* m_pArgs;       // +0x58
    CSQSharedState* m_pState; // +0x60
    u8 pad68[0x10];
    u32 m_nTop;               // +0x78
    u8 pad7c[0x0c];
    CSQObject* m_pStack;      // +0x88
};

struct BitWriter
{
    u8* m_pBuf;      // +0x00
    u32 m_pad08;
    s32 m_nMaxBits;  // +0x0c
    s32 m_nCurBit;   // +0x10
    u8 m_bOverflow;  // +0x14
};

static volatile u64 g_ltcgSink;

extern "C"
{
    extern u8 g_SQType_141f30cf0; // 0x141f30cf0
    void __fastcall sub_140702cc0(void* obj, s32 idx);
    void __fastcall sq_error_cb_141055b50(void* handler, CSQVM* vm);
    s32 __fastcall sub_1405abdd0(CSQVM* vm, const char* name, s32 flags);
}

static DECOMP_NOINLINE void* sub_141056980(CSQVM* /*vm*/, CSQObject* val, void* typeDesc)
{
    if (!val)
    {
        if (static_cast<s32>(g_ltcgSink) < 1)
            g_ltcgSink = g_ltcgSink + 1;
        return nullptr;
    }
    if ((val->m_nType & 0x408000u) == 0)
        return nullptr;
    u8* obj = reinterpret_cast<u8*>(val->m_uRaw);
    void* inst = *reinterpret_cast<void**>(obj + 0x50);
    if (!inst)
        return nullptr;
    if (!typeDesc)
        return inst;
    u8* cls = *reinterpret_cast<u8**>(obj + 0x48);
    u8* cur = *reinterpret_cast<u8**>(cls + 0xa8);
    if (cur == typeDesc)
        return inst;
    if ((reinterpret_cast<u64>(cur) & 0xffffffff00000000ULL) == 0xfff7fff700000000ULL)
        return nullptr;
    for (u8* base = *reinterpret_cast<u8**>(cur + 0x18); base; base = *reinterpret_cast<u8**>(base + 0x18))
    {
        if (base == typeDesc)
            return inst;
    }
    return nullptr;
}

static DECOMP_NOINLINE void sub_1401f9620(BitWriter* bw, u32 val, s32 numBits, s32, s32)
{
    if (bw->m_nCurBit + numBits > bw->m_nMaxBits)
        bw->m_bOverflow = 1;
    else
        g_ltcgSink = val;
}

extern "C" __declspec(dllexport) void* __keep_ag_w6k_ltcg_sq(CSQVM* vm, CSQObject* v, void* t)
{
    return sub_141056980(vm, v, t);
}

static FORCEINLINE s32 SQ_Finish0(CSQVM* vm)
{
    CSQSharedState* st = vm->m_pState;
    if (st->m_nErrorFlag == 0)
        return 0;
    sq_error_cb_141055b50(st->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQ_Finish1(CSQVM* vm)
{
    CSQSharedState* st = vm->m_pState;
    if (st->m_nErrorFlag == 0)
        return 1;
    sq_error_cb_141055b50(st->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQ_GetInt(const CSQObject* arg)
{
    return (arg->m_nType == 0x05000002u) ? arg->m_nInt : static_cast<s32>(arg->m_flFloat);
}

static FORCEINLINE void SQ_AssignObj(CSQObject& dst, const CSQObject& src)
{
    if (src.m_nType & 0x08000000u)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_nType & 0x08000000u)
    {
        SQRefCounted* old = dst.m_pRef;
        dst = src;
        if (!--old->m_nRefCount)
            old->Release();
    }
    else
    {
        dst = src;
    }
}

static FORCEINLINE s32 SQ_PushObj(CSQVM* vm, const CSQObject& obj)
{
    u32 idx = vm->m_nTop;
    vm->m_nTop = idx + 1;
    SQ_AssignObj(vm->m_pStack[idx], obj);
    return SQ_Finish1(vm);
}

} // namespace AgW6kLtcgSq

using namespace AgW6kLtcgSq;

extern "C" {

// @decomp va=0x14070b770 symbol=sub_14070b770 status=cleaned name=sub_14070b770 subsys=client_entities
DECOMP_NOINLINE s32 sub_14070b770(CSQVM* vm)
{
    CSQObject* base = vm->m_pArgs;
    s32 idx = SQ_GetInt(&base[2]);
    CSQObject arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_141f30cf0);
    sub_140702cc0(obj, idx);
    return SQ_Finish0(vm);
}

// @decomp va=0x1408a6150 symbol=sub_1408a6150 status=cleaned name=sub_1408a6150 subsys=client_entities
DECOMP_NOINLINE bool sub_1408a6150(BitWriter* bw, s32, u32 a, u32 b, s32 numBits)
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
        sub_1401f9620(bw, b, numBits, 0, 0);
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

// @decomp va=0x1406b2b50 symbol=sub_1406b2b50 status=cleaned name=sub_1406b2b50 subsys=client_entities
DECOMP_NOINLINE s32 sub_1406b2b50(CSQVM* vm)
{
    const char* name = vm->m_pArgs[1].m_pString->m_szText;
    CSQObject result;
    result.m_nType = 0x05000002u;
    result.m_nPad04 = 0;
    result.m_nRaw64 = 0;
    result.m_nInt = sub_1405abdd0(vm, name, 4);
    return SQ_PushObj(vm, result);
}

} // extern "C"
