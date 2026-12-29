// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from particle_ops_ltcg_7.cpp ---
namespace ag_u0 {
// Source Engine intrusive list unlink helper (LTCG).


struct PhysListNode30
{
    u8              pad00[0x30];
    PhysListNode30* next; // +0x30
    PhysListNode30* prev; // +0x38
};

struct PhysList30
{
    u8              pad00[0x18];
    PhysListNode30* head; // +0x18
    PhysListNode30* tail; // +0x20
    u8              pad28[0x08];
    s64             count; // +0x30
    u8              pad38[0x08];
    u8              lock[16]; // +0x40
};

static DECOMP_NOINLINE bool sub_1403de1a0(void* list, void* node, void* lock)
{
    (void)list;
    u8* base = *static_cast<u8**>(lock);
    if (!base)
        return false;
    s64 idx = *reinterpret_cast<s64*>(static_cast<u8*>(lock) + 8);
    if (idx < 0)
        return false;
    s64 cap = *reinterpret_cast<s64*>(base + 8);
    if (idx >= cap)
        return false;
    u8* start = base + 0x10;
    if (static_cast<u8*>(node) >= start && static_cast<u8*>(node) < start + cap * 24)
        return static_cast<u8*>(node) == start + idx * 24;
    return false;
}

// @decomp va=0x140f40030 symbol=Phys_UnlinkNode30 status=cleaned name=sub_140f40030 subsys=particles
extern "C" DECOMP_NOINLINE void Phys_UnlinkNode30(PhysList30* list, PhysListNode30* node)
{
    if (!node || sub_1403de1a0(list, node, list->lock))
        return;
    if (node->next == node)
        return;
    if (node->next)
        node->next->prev = node->prev;
    else
        list->head = node->prev;
    if (node->prev)
        node->prev->next = node->next;
    else
        list->tail = node->next;
    node->prev = node;
    node->next = node;
    --list->count;
}
} // namespace ag_u0

// --- Merged from particle_ops_ltcg_8.cpp ---
namespace ag_u1 {
// Source Engine Squirrel script binding wrappers batch 2 (LTCG callee preservation).

namespace
{
struct Vec3
{
    float x;
    float y;
    float z;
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
    };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQSharedState
{
    u8    pad_00[0x4428];
    void* errCtx;
    u8    pad_4430[0x08];
    s32   errFlag;
};

struct SQVM
{
    u8             pad_00[0x54];
    s32            topBase;
    SQVal*         stackBase;
    SQSharedState* sharedState;
    u8             pad_68[0x10];
    s32            top;
};
} // namespace

static volatile u64 g_sqLtcgSink2;

// Minimal SQ runtime stub matching dead first param (vm) and clobbered r9 / preserved r10,r11.
static DECOMP_NOINLINE void* sub_141056980(SQVM* /*vm*/, SQVal* val, void* typeDesc)
{
    if (!val)
    {
        if (static_cast<s32>(g_sqLtcgSink2) < 1)
            g_sqLtcgSink2 = g_sqLtcgSink2 + 1;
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

extern "C" {
extern void* g_SQType_1423a29d0;

void __fastcall sub_140b81ac0(void* obj, s32 a, s32 b, s32 c, s32 d, s32 e);
void __fastcall Script_GrantClientSidePickup_Internal(void* obj, s32 a, s32 b, const Vec3* v, s32 c, s32 d, s32 e);
void __fastcall sub_140b821a0(void* obj, s32 a, s32 b, s32 c, const Vec3* v1, const Vec3* v2, s32 d, s32 e);
void __fastcall sub_141055b50(void* errCtx, SQVM* vm);
}

extern "C" __declspec(dllexport) void* __keep_ag_w4d_part_sq2_ltcg(SQVM* vm, SQVal* v, void* t)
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

static FORCEINLINE s32 FinishSQCall(SQVM* vm)
{
    SQSharedState* ss = vm->sharedState;
    if (ss->errFlag == 0)
        return 0;
    sub_141055b50(ss->errCtx, vm);
    return -1;
}

// @decomp va=0x140bc92a0 symbol=sub_140bc92a0 status=cleaned name=sub_140bc92a0 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140bc92a0(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 e = SQGetInt(&base[6]);
    s32 d = SQGetInt(&base[5]);
    s32 c = SQGetInt(&base[4]);
    s32 b = SQGetInt(&base[3]);
    s32 a = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_1423a29d0);
    sub_140b81ac0(obj, a, b, c, d, e);
    return FinishSQCall(vm);
}

// @decomp va=0x140bc9a10 symbol=sub_140bc9a10 status=cleaned name=sub_140bc9a10 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140bc9a10(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 e = SQGetInt(&base[7]);
    s32 d = SQGetInt(&base[6]);
    s32 c = SQGetInt(&base[5]);
    s32 b = SQGetInt(&base[3]);
    s32 a = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_1423a29d0);
    Script_GrantClientSidePickup_Internal(obj, a, b, SQGetVec(&base[4]), c, d, e);
    return FinishSQCall(vm);
}

// @decomp va=0x140bc90a0 symbol=sub_140bc90a0 status=cleaned name=sub_140bc90a0 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140bc90a0(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 e = SQGetInt(&base[8]);
    s32 d = SQGetInt(&base[7]);
    s32 c = SQGetInt(&base[4]);
    s32 b = SQGetInt(&base[3]);
    s32 a = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_1423a29d0);
    sub_140b821a0(obj, a, b, c, SQGetVec(&base[5]), SQGetVec(&base[6]), d, e);
    return FinishSQCall(vm);
}
} // namespace ag_u1

// --- Merged from particle_ops_ltcg_9.cpp ---
namespace ag_u2 {
// Source Engine Squirrel script binding wrappers (LTCG callee preservation).

namespace
{
struct Vec3
{
    float x;
    float y;
    float z;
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
    };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQSharedState
{
    u8    pad_00[0x4428];
    void* errCtx;
    u8    pad_4430[0x08];
    s32   errFlag;
};

struct SQVM
{
    u8             pad_00[0x54];
    s32            topBase;
    SQVal*         stackBase;
    SQSharedState* sharedState;
    u8             pad_68[0x10];
    s32            top;
};
} // namespace

static volatile u64 g_sqLtcgSink;

// Minimal SQ runtime stub matching dead first param (vm) and clobbered r9 / preserved r10,r11.
static DECOMP_NOINLINE void* sub_141056980(SQVM* /*vm*/, SQVal* val, void* typeDesc)
{
    if (!val)
    {
        if (static_cast<s32>(g_sqLtcgSink) < 1)
            g_sqLtcgSink = g_sqLtcgSink + 1;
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

extern "C" {
extern void* g_SQType_1423a29d0;

void __fastcall sub_140b82b40(void* obj, s32 idx, const Vec3* v);
void __fastcall sub_140b828a0(void* obj, s32 idx, const Vec3* v);
void __fastcall sub_140bb52e0(void* a, void* b);
void __fastcall sub_140b82a30(void* obj, s32 a, s32 b);
void __fastcall sub_140b82bf0(void* obj, s32 idx, void* other);
void __fastcall sub_140bb61d0(void* obj, s32 a, s32 b, float c);
void __fastcall sub_140b81790(void* obj, s32 a, s32 b, s32 c);
void __fastcall sub_140b81de0(void* obj, s32 a, s32 b, s32 c, const Vec3* v1, const Vec3* v2);
void __fastcall sub_140b82dd0(void* obj, s32 a, void* other, s32 b, s32 c);
void __fastcall sub_140b5f4b0(void* self, void* ent, bool flag, float f, bool b2, const char* s, s32 mode);
void __fastcall sub_141055b50(void* errCtx, SQVM* vm);
}

extern "C" __declspec(dllexport) void* __keep_ag_w4d_part_sq_ltcg(SQVM* vm, SQVal* v, void* t)
{
    return sub_141056980(vm, v, t);
}

static FORCEINLINE s32 SQGetInt(const SQVal* v)
{
    return (v->type == 0x5000002u) ? v->i : static_cast<s32>(v->f);
}

static FORCEINLINE float SQGetFloat(const SQVal* v)
{
    return (v->type == 0x5000004u) ? v->f : static_cast<float>(v->i);
}

static FORCEINLINE const Vec3* SQGetVec(const SQVal* v)
{
    return reinterpret_cast<const Vec3*>(reinterpret_cast<const u8*>(v) + 4);
}

static FORCEINLINE s32 FinishSQCall(SQVM* vm)
{
    SQSharedState* ss = vm->sharedState;
    if (ss->errFlag == 0)
        return 0;
    sub_141055b50(ss->errCtx, vm);
    return -1;
}

// @decomp va=0x140bc8c10 symbol=sub_140bc8c10 status=cleaned name=sub_140bc8c10 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140bc8c10(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 idx = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_1423a29d0);
    sub_140b82b40(obj, idx, SQGetVec(&base[3]));
    return FinishSQCall(vm);
}

// @decomp va=0x140bc8c90 symbol=sub_140bc8c90 status=cleaned name=sub_140bc8c90 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140bc8c90(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 idx = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_1423a29d0);
    sub_140b828a0(obj, idx, SQGetVec(&base[3]));
    return FinishSQCall(vm);
}

// @decomp va=0x140bc5f60 symbol=sub_140bc5f60 status=cleaned name=sub_140bc5f60 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140bc5f60(SQVM* vm)
{
    SQVal arg2 = vm->stackBase[2];
    void* other = sub_141056980(vm, &arg2, &g_SQType_1423a29d0);
    SQVal arg1 = vm->stackBase[1];
    void* self = sub_141056980(vm, &arg1, &g_SQType_1423a29d0);
    sub_140bb52e0(self, other);
    return FinishSQCall(vm);
}

// @decomp va=0x140bc8ae0 symbol=sub_140bc8ae0 status=cleaned name=sub_140bc8ae0 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140bc8ae0(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 b = SQGetInt(&base[3]);
    s32 a = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_1423a29d0);
    sub_140b82a30(obj, a, b);
    return FinishSQCall(vm);
}

// @decomp va=0x140bc8b70 symbol=sub_140bc8b70 status=cleaned name=sub_140bc8b70 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140bc8b70(SQVM* vm)
{
    SQVal arg3 = vm->stackBase[3];
    void* other = sub_141056980(vm, &arg3, &g_SQType_1423a29d0);
    SQVal* base = vm->stackBase;
    s32 idx = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_1423a29d0);
    sub_140b82bf0(obj, idx, other);
    return FinishSQCall(vm);
}

// @decomp va=0x140bc75c0 symbol=sub_140bc75c0 status=cleaned name=sub_140bc75c0 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140bc75c0(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    float c = SQGetFloat(&base[4]);
    s32 b = SQGetInt(&base[3]);
    s32 a = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_1423a29d0);
    sub_140bb61d0(obj, a, b, c);
    return FinishSQCall(vm);
}

// @decomp va=0x140bc9390 symbol=sub_140bc9390 status=cleaned name=sub_140bc9390 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140bc9390(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 c = SQGetInt(&base[4]);
    s32 b = SQGetInt(&base[3]);
    s32 a = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_1423a29d0);
    sub_140b81790(obj, a, b, c);
    return FinishSQCall(vm);
}

// @decomp va=0x140bc91c0 symbol=sub_140bc91c0 status=cleaned name=sub_140bc91c0 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140bc91c0(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 c = SQGetInt(&base[4]);
    s32 b = SQGetInt(&base[3]);
    s32 a = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_1423a29d0);
    sub_140b81de0(obj, a, b, c, SQGetVec(&base[5]), SQGetVec(&base[6]));
    return FinishSQCall(vm);
}

// @decomp va=0x140bc89f0 symbol=sub_140bc89f0 status=cleaned name=sub_140bc89f0 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140bc89f0(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 c = SQGetInt(&base[5]);
    s32 b = SQGetInt(&base[4]);
    SQVal arg3 = base[3];
    void* other = sub_141056980(vm, &arg3, &g_SQType_1423a29d0);
    base = vm->stackBase;
    s32 a = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_1423a29d0);
    sub_140b82dd0(obj, a, other, b, c);
    return FinishSQCall(vm);
}

// @decomp va=0x140b5fa00 symbol=sub_140b5fa00 status=cleaned name=sub_140b5fa00 subsys=particles
extern "C" DECOMP_NOINLINE void sub_140b5fa00(void* self, SQVM* vm)
{
    SQVal arg1 = vm->stackBase[1];
    void* ent = (arg1.type == 0x1000001u) ? nullptr : sub_141056980(vm, &arg1, &g_SQType_1423a29d0);
    s32 nargs = vm->top - vm->topBase;
    const char* s = (nargs >= 3) ? reinterpret_cast<const char*>(vm->stackBase[2].u) + 0x40 : nullptr;
    bool flag;
    if (nargs >= 4)
        flag = (vm->stackBase[3].i == 1);
    else
        flag = (!s || s[0] == 0);
    float f = (nargs >= 5) ? SQGetFloat(&vm->stackBase[4]) : 0.0f;
    sub_140b5f4b0(self, ent, flag, f, false, s, 0);
}

// @decomp va=0x140b5fad0 symbol=sub_140b5fad0 status=cleaned name=sub_140b5fad0 subsys=particles
extern "C" DECOMP_NOINLINE void sub_140b5fad0(void* self, SQVM* vm)
{
    SQVal arg1 = vm->stackBase[1];
    void* ent = (arg1.type == 0x1000001u) ? nullptr : sub_141056980(vm, &arg1, &g_SQType_1423a29d0);
    s32 nargs = vm->top - vm->topBase;
    s32 mode = (nargs >= 3) ? SQGetInt(&vm->stackBase[2]) : 0;
    bool flag = (nargs >= 4) ? (vm->stackBase[3].i == 1) : (mode == 0);
    float f = (nargs >= 5) ? SQGetFloat(&vm->stackBase[4]) : 0.0f;
    sub_140b5f4b0(self, ent, flag, f, true, nullptr, mode);
}
} // namespace ag_u2
