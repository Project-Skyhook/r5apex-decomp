// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <stddef.h>
#include <stdlib.h>

// --- Merged from engine_ops_ltcg.cpp ---
namespace ag_u0 {
// Source Engine: Engine core mutex-guarded global list insertion under LTCG.

extern u8 g_ListMutex[];     // 0x15fa45c80
extern s32 g_ListNextId;     // 0x141716e18
extern u8 g_ListHead[];      // 0x14b377748
extern void* g_ListLastNode; // 0x14b377740
extern "C" s32 __fastcall Mtx_Lock(void* mtx);   // 0x141159080
extern "C" s32 __fastcall Mtx_Unlock(void* mtx); // 0x1411590e0
extern "C" void __fastcall Mtx_Throw(s32 err);   // 0x141158ba8

// Non-annotated helper mirroring the retail LTCG list-insert callee (0x1401f3d90) whose 2nd/4th args are dead.
static DECOMP_NOINLINE void* List_Insert_Stub(void* head, s32 unused1, s32 id, s32 unused2, void* val)
{
    (void)unused1;
    (void)unused2;
    reinterpret_cast<void**>(head)[id & 1] = val;
    return head;
}

// External anchor preventing LTCG from constant-propagating g_ListHead into List_Insert_Stub.
extern "C" __declspec(dllexport) void* __fastcall Keep_List_Insert_Ref(void* head, s32 id, void* val)
{
    return List_Insert_Stub(head, 0, id, 0, val);
}

// @decomp va=0x1401f0b20 symbol=GlobalList_PushLocked status=cleaned name=GlobalList_PushLocked subsys=engine_core
extern "C" __declspec(dllexport) DECOMP_NOINLINE void __fastcall GlobalList_PushLocked(void* val)
{
    s32 err = Mtx_Lock(g_ListMutex);
    if (err)
        Mtx_Throw(err);
    s32 id = g_ListNextId;
    g_ListNextId = id + 1;
    g_ListLastNode = List_Insert_Stub(g_ListHead, 0, id, 0, val);
    err = Mtx_Unlock(g_ListMutex);
    if (err)
        Mtx_Throw(err);
}
} // namespace ag_u0

// --- Merged from engine_ops_ltcg_2.cpp ---
namespace ag_u1 {
// Engine core: buffer alignment helper.

typedef unsigned char u8;
typedef unsigned long long u64;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct AlignPool_w2fb3 {
    u64 pad00;
    u64 pad08;
    u64 m_size;
    u64 pad18;
    u64 pad20;
    void* m_pBase;
    u64 m_token;
};

extern "C" {
    extern u64 g_poolToken_w2fb3;
}

// @decomp va=0x140469990 size=64 status=cleaned symbol=sub_140469990
extern "C" DECOMP_NOINLINE void sub_140469990(AlignPool_w2fb3* self, u8* buf, u64 size) {
    u64 mis = reinterpret_cast<u64>(buf) & 0xfu;
    u64 pad;
    if (mis == 0) {
        pad = 0;
    } else {
        pad = (-static_cast<s64>(mis)) & 0xfu;
    }
    buf += pad;
    size -= pad;
    self->m_pBase = buf;
    u64 hdr = size | 1;
    self->m_size = size;
    *reinterpret_cast<u64*>(buf + 8) = hdr;
    u64 tok = g_poolToken_w2fb3;
    *reinterpret_cast<u64*>(buf + size + 8) = 0x50;
    self->m_token = tok;
}
} // namespace ag_u1

// --- Merged from engine_ops_ltcg_3.cpp ---
namespace ag_u2 {
// Engine core memory vector purge helper.

typedef unsigned char u8;
typedef unsigned long long u64;
typedef int s32;
typedef long long s64;

struct IMemAlloc {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct UtlMem {
    void* m_ptr; // 0x00
    u64 m_cap;   // 0x08
    s64 m_grow;  // 0x10
};

struct VecElem224 {
    UtlMem m_mem; // 0x00
    u64 m_val18;  // 0x18
    u8 pad20[0x10];
};
static_assert(sizeof(VecElem224) == 0x30, "VecElem224 size");

struct Vec224 {
    VecElem224* m_data; // 0x00
    u8 pad08[0x10];
    s32 m_count;        // 0x18
};

extern "C" {
    extern IMemAlloc* g_pMemAlloc;             // 0x14d40b538
    IMemAlloc* __cdecl CreateGlobalMemAlloc(); // 0x140462930
}

static __forceinline IMemAlloc* EnsureMemAlloc() {
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

extern "C" {

// @decomp va=0x140224e90 size=198 status=cleaned symbol=sub_140224e90
void __fastcall sub_140224e90(Vec224* self) {
    for (s64 i = self->m_count - 1; i >= 0; --i) {
        VecElem224& e = self->m_data[i];
        e.m_val18 = 0;
        if (e.m_mem.m_grow >= 0) {
            if (e.m_mem.m_ptr) {
                EnsureMemAlloc()->Free(e.m_mem.m_ptr);
                e.m_mem.m_ptr = nullptr;
            }
            e.m_mem.m_cap = 0;
        }
    }
    self->m_count = 0;
}

} // extern "C"
} // namespace ag_u2

// --- Merged from engine_ops_ltcg_4.cpp ---
namespace ag_u3 {
// Engine core intrusive linked-list unlink helper (LTCG).

struct EngListNode60
{
    u8             pad00[0x60];
    EngListNode60* next; // +0x60
    EngListNode60* prev; // +0x68
};

struct EngList60
{
    u8             pad00[0x18];
    EngListNode60* head; // +0x18
    EngListNode60* tail; // +0x20
    u8             pad28[0x08];
    s64            count; // +0x30
    u8             pad38[0x08];
    u8             lock[16]; // +0x40
};

static DECOMP_NOINLINE bool IsAfter_1402a1720(void* list, void* node, void* lock)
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

extern "C" {

// @decomp va=0x1402a1230 size=111 status=cleaned symbol=Phys_UnlinkNode60_1402A1230
DECOMP_NOINLINE void Phys_UnlinkNode60_1402A1230(EngList60* list, EngListNode60* node)
{
    if (!node || IsAfter_1402a1720(list, node, list->lock))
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

} // extern "C"
} // namespace ag_u3

// --- Merged from engine_ops_ltcg_5.cpp ---
namespace ag_u4 {
// Source Engine: Engine core LTCG sound emission wrappers and shadow quality setter.

extern "C" void __fastcall Engine_EmitSoundTail(void* a, void* b, bool c, f32 d, void* e, void* f, void* g); // 0x14022b700

static DECOMP_NOINLINE void __fastcall Engine_EmitSound_Stub(void* a, void* b, bool c, f32 d, void* e, void* f, void* /*unused7*/, void* g)
{
    Engine_EmitSoundTail(a, b, c, d, e, f, g);
}
extern "C" __declspec(dllexport) void _ltcg_keep_emit_sound_stub(void* a, void* b, bool c, f32 d, void* e, void* f, void* u, void* g)
{
    Engine_EmitSound_Stub(a, b, c, d, e, f, u, g);
}

// =============================================================================
// 0x140204680 CEngineClient::vfunc_223
// =============================================================================
// @decomp va=0x140204680 symbol=CEngineClient_vfunc_223 status=cleaned name=CEngineClient::vfunc_223 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CEngineClient_vfunc_223(void* /*self*/, void* a, void* b, bool c, f32 d, void* e, void* f, void* g)
{
    Engine_EmitSound_Stub(a, b, c, d, e, f, nullptr, g);
}

// =============================================================================
// 0x1402018e0 CEngineClient::vfunc_0
// =============================================================================
// @decomp va=0x1402018e0 symbol=CEngineClient_vfunc_0 status=cleaned name=CEngineClient::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* __fastcall CEngineClient_vfunc_0(void* /*self*/, void* outBuf, void* a, bool b, f32 c, void* d)
{
    Engine_EmitSound_Stub(a, nullptr, b, c, d, nullptr, nullptr, outBuf);
    return outBuf;
}

// =============================================================================
// 0x1401fd710 Shadow_ApplyQuality
// =============================================================================
struct ConVarF32Shadow
{
    void** vtable;
    u8 pad08[0x60];
    f32 value; // +0x68
};

extern ConVarF32Shadow* g_cvShadowQuality; // 0x141731f88
extern s32 g_ShadowQualityVal;             // 0x14b37bd58
extern f32 g_ShadowQualityCached;          // 0x14b37bf74

static FORCEINLINE void UpdateShadowQuality(s32 quality)
{
    g_ShadowQualityVal = quality;
    ConVarF32Shadow* cv = g_cvShadowQuality;
    f32 prev = cv->value;
    void** vt = cv->vtable;
    g_ShadowQualityCached = prev;
    typedef void (__fastcall* SetFloatFn)(ConVarF32Shadow*, f32);
    ((SetFloatFn*)vt)[0x78 / 8](cv, 0.0f);
}

// @decomp va=0x1401fd710 symbol=Shadow_ApplyQuality status=cleaned name=sub_1401fd710 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall Shadow_ApplyQuality(s32 quality)
{
    if (quality <= 0)
        quality = 2;
    UpdateShadowQuality(quality);
}

struct ShadowCommand
{
    u32 pad;
    s32 argc;
    u8 pad8[0x408];
    const char* argv[2];
};

// @decomp va=0x1401fd740 symbol=Shadow_SetQuality status=cleaned name=sub_1401fd740 subsys=engine_core
extern "C" DECOMP_NOINLINE void Shadow_SetQuality(const ShadowCommand* args)
{
    if (args->argc == 1)
    {
        UpdateShadowQuality(2);
    }
    else if (args->argc == 2 && atoi(args->argv[1]) > 0)
    {
        const char* value = "";
        if (args->argc > 1) value = args->argv[1];
        if (atoi(value) < 5)
        {
            const char* text = "";
            if (args->argc > 1) text = args->argv[1];
            Shadow_ApplyQuality(atoi(text));
        }
    }
}
} // namespace ag_u4

// --- Merged from engine_ops_ltcg_6.cpp ---
namespace ag_u5 {
// Engine Core: Lazy global table initialization helper.

struct IMemAlloc_elt_w6e {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" {
    extern IMemAlloc_elt_w6e* g_pMemAlloc;              // 0x14d40b538
    IMemAlloc_elt_w6e* __cdecl CreateGlobalMemAlloc();  // 0x140462930
    extern u8 g_Table47fInited_w6e;                     // 0x1696cc5c9
    extern void* g_pTable47f_w6e;                       // 0x14d40e7d0
    void Table47f_SideEffect_w6e(void* p, u16 a, bool b);
}

static DECOMP_NOINLINE void Table47f_Init_w6e(void* obj, s32 /*unused*/, u16 a, bool b)
{
    Table47f_SideEffect_w6e(obj, a, b);
}

extern "C" __declspec(dllexport) void Keep_Table47f_Init_w6e(void* obj, u16 a, bool b)
{
    Table47f_Init_w6e(obj, 0, a, b);
}

// @decomp va=0x14047fdc0 symbol=GlobalTable47f_InitOnce_w6e status=cleaned name=sub_14047fdc0 subsys=engine_core
extern "C" DECOMP_NOINLINE void __cdecl GlobalTable47f_InitOnce_w6e()
{
    if (!g_Table47fInited_w6e)
    {
        IMemAlloc_elt_w6e* pAlloc = g_pMemAlloc;
        if (!pAlloc)
        {
            pAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc = pAlloc;
        }
        u8* obj = (u8*)pAlloc->Alloc(0x68);
        if (obj)
        {
            Table47f_Init_w6e(obj, 0, 0x20, 0);
            *(u64*)(obj + 0x60) = 0;
        }
        else
        {
            obj = nullptr;
        }
        g_pTable47f_w6e = obj;
        g_Table47fInited_w6e = 1;
    }
}
} // namespace ag_u5
