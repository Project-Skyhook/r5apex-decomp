// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from c_client_ops_ltcg.cpp ---
namespace ag_u0 {
// Client entity destructor (LTCG).

namespace AgNm1ClientLtcg
{
struct MemAllocVtbl
{
    void* m_pad[5];
    void (*Free)(void* self, void* ptr); // +0x28
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};
} // namespace AgNm1ClientLtcg

extern "C" void* g_p72CVtbl00_141428820;
extern "C" void* g_p72CVtbl10_14142AC30;
extern "C" AgNm1ClientLtcg::MemAlloc* g_pMemAlloc_14D40B538;
extern "C" AgNm1ClientLtcg::MemAlloc* MemAlloc_Get_140462930();
extern "C" void Unlink72C_14072F3B0(void* a, void* self);
extern "C" void Base72C_14072E010(void* self);
extern "C" void List72C_Clear_1406B3190(void* list);
extern "C" void Anim72C_Dtor_140715BB0(void* self);

// @decomp va=0x14072ca20 symbol=Obj72C_Dtor_14072CA20 status=cleaned name=sub_14072ca20 subsys=client_entities
extern "C" DECOMP_NOINLINE void Obj72C_Dtor_14072CA20(u8* self)
{
    *reinterpret_cast<void**>(self) = &g_p72CVtbl00_141428820;
    *reinterpret_cast<void**>(self + 0x10) = &g_p72CVtbl10_14142AC30;
    void* obj = *reinterpret_cast<void**>(self + 0xA8);
    if (obj)
        Unlink72C_14072F3B0(obj, self);
    Base72C_14072E010(self);
    u8* list = self + 0xF8;
    List72C_Clear_1406B3190(list);
    if (*reinterpret_cast<s64*>(list + 0x10) >= 0)
    {
        if (*reinterpret_cast<void**>(list))
        {
            AgNm1ClientLtcg::MemAlloc* alloc = g_pMemAlloc_14D40B538;
            if (!alloc)
            {
                alloc = MemAlloc_Get_140462930();
                g_pMemAlloc_14D40B538 = alloc;
            }
            alloc->vtbl->Free(alloc, *reinterpret_cast<void**>(list));
            *reinterpret_cast<void**>(list) = nullptr;
        }
        *reinterpret_cast<u64*>(list + 0x08) = 0;
    }
    Anim72C_Dtor_140715BB0(self);
}
} // namespace ag_u0

// --- Merged from c_client_ops_ltcg_10.cpp ---
namespace ag_u1 {
// Source Engine: Client weapon attachment/origin lookup (LTCG).

struct Vec3_w6c { f32 x, y, z; };

struct StudioHdr_9f5
{
    u8 pad00[0x2b0];
    const char* names[14]; // +0x2b0
    u32 count;             // +0x320
};

struct WeaponData_9f5
{
    u8 pad00[0x16b8];
    StudioHdr_9f5* hdr; // +0x16b8
};

struct EntityModel_9f5
{
    u8 pad00[0x178c];
    s32 numAttachments;   // +0x178c
    s32 attachments[1];   // +0x1790
};

struct Ent_9f5
{
    void** vtbl;
    u8 pad08[0x1a2c];
    s32 modelIdx; // +0x1a34
};

extern "C" {
    extern u8* g_ModelTable_9f5; // 0x1409f5e43 + 0x24d16776
    void FallbackAngles_Sink(Ent_9f5* ent, Vec3_w6c* out, Vec3_w6c* tmp);
}

static DECOMP_NOINLINE void Ent_GetFallbackAngles_9f5c30(Ent_9f5* ent, s32 /*unused*/, Vec3_w6c* out, Vec3_w6c* tmp)
{
    FallbackAngles_Sink(ent, out, tmp);
}

// @decomp va=0x1409f5d90 symbol=Ent_GetSlotOrigin_9f5d90 status=cleaned name=sub_1409f5d90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vec3_w6c* Ent_GetSlotOrigin_9f5d90(Vec3_w6c* out, Ent_9f5* ent, WeaponData_9f5* wepData, u64 slotIdx)
{
    Vec3_w6c tmpPos;
    if (((bool (*)(Ent_9f5*))ent->vtbl[0x4c0 / 8])(ent))
    {
        StudioHdr_9f5* hdr = wepData->hdr;
        if (hdr->count > 0)
        {
            u8* model = ((u8* (*)(Ent_9f5*))ent->vtbl[0x110 / 8])(ent);
            u8* sub = model + 0x10;
            s32 idx = ((s32 (*)(u8*, const char*))(*(void***)sub)[0xd0 / 8])(sub, hdr->names[slotIdx]);
            if (((bool (*)(u8*, s32, Vec3_w6c*))(*(void***)model)[0x298 / 8])(model, idx, &tmpPos))
            {
                *out = tmpPos;
                return out;
            }
        }
    }
    if (((bool (*)(Ent_9f5*))ent->vtbl[0x598 / 8])(ent))
    {
        EntityModel_9f5* em = (EntityModel_9f5*)(g_ModelTable_9f5 + (s64)ent->modelIdx * 0x1ac8);
        if (em->numAttachments > 0)
        {
            s32 idx = em->attachments[slotIdx % (u64)(s64)em->numAttachments];
            if (((bool (*)(Ent_9f5*, s32, Vec3_w6c*))ent->vtbl[0x298 / 8])(ent, idx, &tmpPos))
            {
                *out = tmpPos;
                return out;
            }
        }
    }
    Vec3_w6c outPos, outAng;
    Ent_GetFallbackAngles_9f5c30(ent, 0, &outPos, &outAng);
    *out = outPos;
    return out;
}

extern "C" __declspec(dllexport) Vec3_w6c* __keep_Ent_GetSlotOrigin_9f5d90(Vec3_w6c* out, Ent_9f5* ent, WeaponData_9f5* wepData, u64 slotIdx)
{
    return Ent_GetSlotOrigin_9f5d90(out, ent, wepData, slotIdx);
}
extern "C" __declspec(dllexport) void __keep_Ent_GetFallbackAngles_9f5c30(Ent_9f5* ent, s32 unused, Vec3_w6c* out, Vec3_w6c* tmp)
{
    Ent_GetFallbackAngles_9f5c30(ent, unused, out, tmp);
}
} // namespace ag_u1

// --- Merged from c_client_ops_ltcg_11.cpp ---
namespace ag_u2 {
// Exact client_entities LTCG vgui::URLButton flag setter (wave 6I).

struct BtnFlags_925_w6il
{
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2 : 1;
    u16 b3 : 1;
};

struct BtnObj_925_w6il
{
    void* vtbl;
    u8 pad08[0x316];
    BtnFlags_925_w6il m_Flags;
};

// @decomp va=0x1409257a0 size=71 status=cleaned symbol=URLButton_vfunc_295
extern "C" DECOMP_NOINLINE void URLButton_vfunc_295(BtnObj_925_w6il* self, bool val)
{
    if (val != static_cast<bool>(self->m_Flags.b3))
    {
        u16* pf = reinterpret_cast<u16*>(&self->m_Flags);
        *pf = val ? (*pf | 8) : (*pf & ~8);
        (*reinterpret_cast<void (**)(BtnObj_925_w6il*, s32, s32)>(static_cast<u8*>(self->vtbl) + 0x240))(self, 0, 0);
    }
}
} // namespace ag_u2

// --- Merged from c_client_ops_ltcg_12.cpp ---
namespace ag_u3 {
// Client entity factory with LTCG callee stack reservation.

namespace AgW6kFactory340
{
struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

static IMemAlloc* g_pMemAlloc; // 0x14d40b538
static volatile u64 g_sink;

extern "C" IMemAlloc* CreateAllocator_140462930();

static DECOMP_NOINLINE void* sub_140925400(void* p, s32, s32, s32, s32)
{
    if (p)
        g_sink = reinterpret_cast<u64>(p);
    return p;
}

extern "C" __declspec(dllexport) void* __keep_ag_w6k_factory_340(void* p)
{
    return sub_140925400(p, 0, 0, 0, 0);
}

static FORCEINLINE void* Allocate(size_t n)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateAllocator_140462930();
    return g_pMemAlloc->Alloc(n);
}
} // namespace AgW6kFactory340

using namespace AgW6kFactory340;

// @decomp va=0x1409253b0 symbol=sub_1409253b0 status=cleaned name=sub_1409253b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* sub_1409253b0()
{
    void* storage = Allocate(0x340);
    return storage ? sub_140925400(storage, 0, 0, 0, 0) : nullptr;
}
} // namespace ag_u3

// --- Merged from c_client_ops_ltcg_13.cpp ---
namespace ag_u4 {
// Client entity LTCG script binding, named value reader, and bitstream helpers.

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
} // namespace ag_u4

// --- Merged from c_client_ops_ltcg_14.cpp ---
namespace ag_u5 {
// Client entity LTCG Squirrel binding wrappers.

namespace AgW6kBatch4bLtcg
{

struct Vec3 { float x, y, z; };

struct SQVal
{
    u32 type;
    u32 pad_04;
    union { s32 i; float f; u64 u; };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQSharedState
{
    u8 pad_00[0x4428];
    void* errCtx;
    u8 pad_4430[0x08];
    s32 errFlag;
};

struct SQVM
{
    u8 pad_00[0x54];
    s32 topBase;
    SQVal* stackBase;
    SQSharedState* sharedState;
    u8 pad_68[0x10];
    s32 top;
};

static volatile u64 g_sink;

static DECOMP_NOINLINE void* sub_141056980(SQVM* /*vm*/, SQVal* val, void* typeDesc)
{
    if (!val)
    {
        if (static_cast<s32>(g_sink) < 1)
            g_sink = g_sink + 1;
        return nullptr;
    }
    if ((val->type & 0x408000u) == 0)
        return nullptr;
    u8* obj = reinterpret_cast<u8*>(val->u);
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

extern "C"
{
    extern u8 g_SQType_141f30cf0;
    bool __fastcall SQ_GetReceiver_1410586e0(SQVM*, void**);
    void __fastcall sub_14087a9b0(void*, void*, s32, s32);
    void __fastcall Error_1408ddb70(const char*, ...);
    void __fastcall GetSurvivalLoot_1408cb560(SQVM*, u8*, Vec3);
    void __fastcall sub_141055b50(void*, SQVM*);
}

extern "C" __declspec(dllexport) void* __keep_ag_w6k_batch4b_ltcg(SQVM* vm, SQVal* v, void* t)
{
    return sub_141056980(vm, v, t);
}

static FORCEINLINE s32 SQGetInt(const SQVal* v)
{
    return (v->type == 0x5000002u) ? v->i : static_cast<s32>(v->f);
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SQSharedState* ss = vm->sharedState;
    if (ss->errFlag == 0)
        return ret;
    sub_141055b50(ss->errCtx, vm);
    return -1;
}

} // namespace AgW6kBatch4bLtcg

using namespace AgW6kBatch4bLtcg;

extern "C" {

// @decomp va=0x1408fce50 symbol=sub_1408fce50 status=cleaned name=sub_1408fce50 subsys=client_entities
DECOMP_NOINLINE s32 sub_1408fce50(SQVM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586e0(vm, &receiver))
        return -1;
    SQVal* base = vm->stackBase;
    s32 b = SQGetInt(&base[3]);
    s32 a = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_141f30cf0);
    sub_14087a9b0(receiver, obj, a, b);
    return Finish(vm, 0);
}

// @decomp va=0x1408efc70 symbol=sub_1408efc70 status=cleaned name=sub_1408efc70 subsys=client_entities
DECOMP_NOINLINE s32 sub_1408efc70(SQVM* vm)
{
    s32 result;
    if (vm->top - vm->topBase != 5)
    {
        Error_1408ddb70("Wrong number of arguments for GetSurvivalLootNearbyPlayer. Needs entity player, float distToCheck, bool traceToPlayer, bool sortByDistToPlayer \n");
        result = -1;
    }
    else
    {
        u8* player;
        {
            SQVal arg = vm->stackBase[1];
            player = arg.type == 0x01000001u ? nullptr :
                static_cast<u8*>(sub_141056980(vm, &arg, &g_SQType_141f30cf0));
        }
        const Vec3* pos = reinterpret_cast<Vec3* (*)(u8*)>((*reinterpret_cast<void***>(player))[0x40 / 8])(player);
        GetSurvivalLoot_1408cb560(vm, player, *pos);
        result = 1;
    }
    return Finish(vm, result);
}

} // extern "C"
} // namespace ag_u5

// --- Merged from c_client_ops_ltcg_15.cpp ---
namespace ag_u6 {
// Client entity LTCG Squirrel binding returning bool.

namespace AgW6kSqLtcg3
{

struct SQVal
{
    u32 type;
    u32 pad_04;
    union { s32 i; float f; u64 u; };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQSharedState
{
    u8 pad_00[0x4428];
    void* errCtx;
    u8 pad_4430[0x08];
    s32 errFlag;
};

struct SQVM
{
    u8 pad_00[0x54];
    s32 topBase;
    SQVal* stackBase;
    SQSharedState* sharedState;
    u8 pad_68[0x10];
    s32 top;
};

static volatile u64 g_sink;

static DECOMP_NOINLINE void* sub_141056980(SQVM* /*vm*/, SQVal* val, void* typeDesc)
{
    if (!val)
    {
        if (static_cast<s32>(g_sink) < 1)
            g_sink = g_sink + 1;
        return nullptr;
    }
    if ((val->type & 0x408000u) == 0)
        return nullptr;
    u8* obj = reinterpret_cast<u8*>(val->u);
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

extern "C"
{
    extern u8 g_SQType_141f30cf0;
    bool __fastcall sub_14089d1b0(void*, s32);
    void __fastcall PushBool_141061cd0(SQVM*, u32);
    void __fastcall sub_141055b50(void*, SQVM*);
}

extern "C" __declspec(dllexport) void* __keep_ag_w6k_sq_ltcg3(SQVM* vm, SQVal* v, void* t)
{
    return sub_141056980(vm, v, t);
}

static FORCEINLINE s32 SQGetInt(const SQVal* v)
{
    return (v->type == 0x5000002u) ? v->i : static_cast<s32>(v->f);
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SQSharedState* ss = vm->sharedState;
    if (ss->errFlag == 0)
        return ret;
    sub_141055b50(ss->errCtx, vm);
    return -1;
}

} // namespace AgW6kSqLtcg3

using namespace AgW6kSqLtcg3;

// @decomp va=0x1408fb4b0 symbol=sub_1408fb4b0 status=cleaned name=sub_1408fb4b0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 sub_1408fb4b0(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 idx = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_141f30cf0);
    PushBool_141061cd0(vm, sub_14089d1b0(obj, idx));
    return Finish(vm, 1);
}
} // namespace ag_u6

// --- Merged from c_client_ops_ltcg_16.cpp ---
namespace ag_u7 {
// Client entity LTCG Squirrel bindings.

namespace AgW6kSqLtcg4
{

struct Vec3 { float x, y, z; };

struct SQString
{
    u8 pad[0x40];
    char text[1];
};

struct SQVal
{
    u32 type;
    u32 pad_04;
    union
    {
        s32 i;
        float f;
        u64 u;
        SQString* str;
    };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQSharedState
{
    u8 pad_00[0x4428];
    void* errCtx;
    u8 pad_4430[0x08];
    s32 errFlag;
};

struct SQVM
{
    u8 pad_00[0x54];
    s32 topBase;
    SQVal* stackBase;
    SQSharedState* sharedState;
    u8 pad_68[0x10];
    s32 top;
};

static volatile u64 g_sink;

static DECOMP_NOINLINE void* sub_141056980(SQVM* /*vm*/, SQVal* val, void* typeDesc)
{
    if (!val)
    {
        if (static_cast<s32>(g_sink) < 1)
            g_sink = g_sink + 1;
        return nullptr;
    }
    if ((val->type & 0x408000u) == 0)
        return nullptr;
    u8* obj = reinterpret_cast<u8*>(val->u);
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

extern "C"
{
    extern u8 g_SQType_141f30cf0;
    void __fastcall sub_141055b50(void*, SQVM*);
    void __fastcall sub_140774880(void*, s32, const char*, const char*, s32);
    void __fastcall sub_140702c30(s32, const Vec3*, void*, s32);
}

extern "C" __declspec(dllexport) void* __keep_ag_w6k_sq_ltcg4(SQVM* vm, SQVal* v, void* t)
{
    return sub_141056980(vm, v, t);
}

static FORCEINLINE s32 SQGetInt(const SQVal* v)
{
    return (v->type == 0x5000002u) ? v->i : static_cast<s32>(v->f);
}

static FORCEINLINE const Vec3* SQGetVec(const SQVal* v)
{
    return reinterpret_cast<const Vec3*>(reinterpret_cast<const u8*>(v) + 4);
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SQSharedState* ss = vm->sharedState;
    if (ss->errFlag == 0)
        return ret;
    sub_141055b50(ss->errCtx, vm);
    return -1;
}

} // namespace AgW6kSqLtcg4

using namespace AgW6kSqLtcg4;

extern "C" {

// @decomp va=0x1407b18a0 symbol=sub_1407b18a0 status=cleaned name=sub_1407b18a0 subsys=client_entities
DECOMP_NOINLINE s32 sub_1407b18a0(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 d = SQGetInt(&base[5]);
    const char* c = base[4].str->text;
    const char* b = base[3].str->text;
    s32 a = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_141f30cf0);
    sub_140774880(obj, a, b, c, d);
    return Finish(vm, 0);
}

// @decomp va=0x14070b7f0 symbol=sub_14070b7f0 status=cleaned name=sub_14070b7f0 subsys=client_entities
DECOMP_NOINLINE s32 sub_14070b7f0(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 b = SQGetInt(&base[4]);
    SQVal arg3 = base[3];
    void* obj = sub_141056980(vm, &arg3, &g_SQType_141f30cf0);
    base = vm->stackBase;
    s32 a = SQGetInt(&base[1]);
    sub_140702c30(a, SQGetVec(&base[2]), obj, b);
    return Finish(vm, 0);
}

} // extern "C"
} // namespace ag_u7
