// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from particle_ops_ltcg.cpp ---
namespace ag_u0 {
// Squirrel VM: initializes SQSharedState tables, metamethod names, default delegates, and thread strings.

namespace SqInit
{
struct Allocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t size) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* ptr, size_t size) = 0;
};

struct RefCounted
{
    virtual ~RefCounted() {}
    virtual void Release() = 0;
    u32 m_uiRef;
    void* m_pWeakRef;
};

struct SQString : RefCounted
{
    void* m_sharedstate;
    SQString* m_next;
};

struct SQTable : RefCounted {};
struct SQArray : RefCounted {};
struct SQStringTable
{
    int pad[2];
    int m_numofstrings;
    int pad2;
    int m_unk_10;
    int m_context;
};

extern "C" Allocator* g_pAllocator_14D40B538;
extern "C" u64 g_ContextBytes_14D4F3900[];
extern "C" u64 g_ScriptBytes_14D4F38F8;
extern "C" void* g_SharedStates_14D4E6F00[];
extern "C" Allocator* GetAllocator_140462930();

struct SQSharedState;
extern "C" void SQStringTable_Init_140B349D0(SQStringTable*);
extern "C" SQString* SQString_Create_140B34C60(SQStringTable*, const char*, int);
extern "C" SQTable* SQTable_Alloc_140B1D370(SQSharedState*, int, int);
extern "C" SQArray* SQArray_Alloc_140B1D460(SQSharedState*, int);
extern "C" void SQTable_NewSlot_140B37490(SQTable*, const void*, const void*);
extern "C" void SQSharedState_InitExtra_140B2FBF0(SQSharedState*, void*);
extern "C" SQTable* SQSharedState_CreateDefaultDelegate_140B2F810(SQSharedState*, const void*);

static FORCEINLINE void* SqAlloc(size_t size)
{
    if (!g_pAllocator_14D40B538)
        g_pAllocator_14D40B538 = GetAllocator_140462930();
    return g_pAllocator_14D40B538->Alloc(size);
}

static FORCEINLINE void* SqRealloc(void* ptr, size_t size)
{
    if (!g_pAllocator_14D40B538)
        g_pAllocator_14D40B538 = GetAllocator_140462930();
    return g_pAllocator_14D40B538->Realloc(ptr, size);
}

struct SQObject
{
    u32 _type;
    u32 _pad;
    RefCounted* _unVal;
};

struct SQObjectPtr : SQObject
{
    FORCEINLINE SQObjectPtr() : SQObject{0x1000001, 0, nullptr} {}
    FORCEINLINE SQObjectPtr(int val) : SQObject{0x5000002, 0, nullptr}
    {
        *reinterpret_cast<int*>(&_unVal) = val;
    }
    FORCEINLINE SQObjectPtr(SQTable* t) : SQObject{0xa000020, 0, t}
    {
        _unVal->m_uiRef++;
    }
    FORCEINLINE SQObjectPtr(SQArray* a) : SQObject{0x8000040, 0, a}
    {
        _unVal->m_uiRef++;
    }
    FORCEINLINE SQObjectPtr(SQString* s) : SQObject{0x8000010, 0, s}
    {
        _unVal->m_uiRef++;
    }
    FORCEINLINE ~SQObjectPtr()
    {
        if ((_type & 0x8000000u) && --_unVal->m_uiRef == 0)
            _unVal->Release();
    }
    FORCEINLINE SQObjectPtr& operator=(const SQObjectPtr& o)
    {
        if (o._type & 0x8000000u)
            o._unVal->m_uiRef++;
        if (_type & 0x8000000u)
        {
            RefCounted* old = _unVal;
            *static_cast<SQObject*>(this) = o;
            if (--old->m_uiRef == 0)
                old->Release();
        }
        else
            *static_cast<SQObject*>(this) = o;
        return *this;
    }
};

struct SQObjectPtrVec
{
    int m_context;
    SQObjectPtr* _vals;
    u32 _size;
    u32 _allocated;

    FORCEINLINE void Init(int ctx)
    {
        m_context = ctx;
        _vals = nullptr;
        _size = 0;
        _allocated = 0;
    }

    FORCEINLINE void push_back(const SQObjectPtr& val)
    {
        if (_allocated <= _size)
        {
            u32 oldAlloc = _allocated;
            u32 newAlloc = (_size * 2) ? (_size * 2) : 4;
            u32 oldBytes = oldAlloc * 16;
            u32 newBytes = newAlloc * 16;
            g_ContextBytes_14D4F3900[m_context] += size_t(newBytes) - size_t(oldBytes);
            g_ScriptBytes_14D4F38F8 += size_t(newBytes) - size_t(oldBytes);
            _vals = static_cast<SQObjectPtr*>(SqRealloc(_vals, newBytes));
            _allocated = newAlloc;
        }
        SQObjectPtr* dst = &_vals[_size++];
        *static_cast<SQObject*>(dst) = val;
        if (dst->_type & 0x8000000u)
            dst->_unVal->m_uiRef++;
    }
};

extern "C" void SQVec_Resize_140B241F0(SQObjectPtrVec*, u32, const SQObject&);

struct SQSharedState
{
    char m_scratchpad[64][256];      // 0x0000
    int m_unk_4000;                  // 0x4000
    bool m_unk_4004;                 // 0x4004
    byte pad_4005[0x1b];             // 0x4005
    SQObjectPtrVec* m_metamethods;   // 0x4020
    SQObjectPtr m_metamethodsmap;    // 0x4028
    SQObjectPtrVec* m_systemstrings; // 0x4038
    SQObjectPtrVec* m_types;         // 0x4040
    SQStringTable* m_stringtable;    // 0x4048
    byte pad_4050[0x28];             // 0x4050
    SQObjectPtr m_refs_table;        // 0x4078
    SQObjectPtr m_constructoridx;    // 0x4088
    byte pad_4098[0x8];              // 0x4098
    SQObjectPtr m_consts;            // 0x40a0
    byte pad_40b0[0x28];             // 0x40b0
    SQObjectPtr m_registry;          // 0x40d8
    byte m_extra_40e8[0x70];         // 0x40e8
    SQObjectPtr m_table_4158;        // 0x4158
    byte pad_4168[0x18];             // 0x4168
    void* m_unk_4180;                // 0x4180
    byte pad_4188[0x38];             // 0x4188
    SQObjectPtr m_table_41c0;        // 0x41c0
    SQObjectPtr m_table_41d0;        // 0x41d0
    SQObjectPtr m_table_41e0;        // 0x41e0
    byte pad_41f0[0x88];             // 0x41f0
    SQObjectPtr m_table_4278;        // 0x4278
    void* m_unk_4288;                // 0x4288
    byte pad_4290[0x18];             // 0x4290
    SQObjectPtr m_delegates[13];     // 0x42a8
    byte pad_4378[0x60];             // 0x4378
    SQObjectPtr m_wait;              // 0x43d8
    SQObjectPtr m_spinoff_wait;      // 0x43e8
    SQObjectPtr m_spinoff_wait_solo; // 0x43f8
    SQObjectPtr m_spinoff;           // 0x4408
    SQObjectPtr m_spinoff_delayed;   // 0x4418
    void* m_vm;                      // 0x4428
    int m_context;                   // 0x4430
    byte pad_4434[0x0c];             // 0x4434
    void* m_unk_4440;                // 0x4440
    int m_unk_4448;                  // 0x4448

    FORCEINLINE void* AllocObj(size_t sz)
    {
        g_ContextBytes_14D4F3900[m_context] += sz;
        void* p = SqAlloc(sz);
        g_ScriptBytes_14D4F38F8 += sz;
        return p;
    }
};

static_assert(offsetof(SQStringTable, m_numofstrings) == 0x08, "m_numofstrings");
static_assert(offsetof(SQStringTable, m_unk_10) == 0x10, "m_unk_10");
static_assert(offsetof(SQStringTable, m_context) == 0x14, "m_context");
static_assert(sizeof(SQStringTable) == 0x18, "SQStringTable size");

extern "C" const byte g_Dlg_141724D90[];
extern "C" const byte g_Dlg_1417249D0[];
extern "C" const byte g_Dlg_141725260[];
extern "C" const byte g_Dlg_141724430[];
extern "C" const byte g_Dlg_141724340[];
extern "C" const byte g_Dlg_141725750[];
extern "C" const byte g_Dlg_141725170[];
extern "C" const byte g_Dlg_1417255E0[];
extern "C" const byte g_Dlg_141725420[];
extern "C" const byte g_Dlg_141724F00[];
extern "C" const byte g_Dlg_141725050[];
extern "C" const byte g_Dlg_141724570[];
extern "C" const byte g_Dlg_141725120[];

static FORCEINLINE SQString* MakeStr(SQSharedState* ss, const char* s)
{
    SQString* str = SQString_Create_140B34C60(ss->m_stringtable, s, -1);
    *reinterpret_cast<SQSharedState**>(reinterpret_cast<byte*>(str) + 0x28) = ss;
    return str;
}

static FORCEINLINE void PushTypeName(SQSharedState* ss, const char* s)
{
    ss->m_systemstrings->push_back(SQObjectPtr(MakeStr(ss, s)));
}

static FORCEINLINE void SetMetaMethod(SQSharedState* ss, const char* s, int idx)
{
    ss->m_metamethods->_vals[idx] = SQObjectPtr(MakeStr(ss, s));
    SQTable_NewSlot_140B37490(
        reinterpret_cast<SQTable*>(ss->m_metamethodsmap._unVal),
        &ss->m_metamethods->_vals[idx],
        &SQObjectPtr(idx));
}
}

using namespace SqInit;

// @decomp va=0x140b30070 symbol=SQSharedState_Init_140B30070 status=cleaned name=SQSharedState::Init subsys=particles
extern "C" void SQSharedState_Init_140B30070(SQSharedState* self, void* vm, int context)
{
    self->m_unk_4440 = nullptr;
    self->m_unk_4448 = 0;
    self->m_unk_4288 = nullptr;
    self->m_unk_4004 = false;
    self->m_unk_4000 = 0;
    for (int i = 0; i < 64; ++i)
        self->m_scratchpad[i][0] = 0;

    g_SharedStates_14D4E6F00[context] = self;
    self->m_vm = vm;

    SQStringTable* st = static_cast<SQStringTable*>(self->AllocObj(sizeof(SQStringTable)));
    self->m_stringtable = st;
    st->m_context = self->m_context;
    st->m_numofstrings = 1;
    SQStringTable_Init_140B349D0(st);
    st->m_unk_10 = 0;

    SQObjectPtrVec* mm = static_cast<SQObjectPtrVec*>(self->AllocObj(sizeof(SQObjectPtrVec)));
    self->m_metamethods = mm;
    mm->Init(self->m_context);
    {
        SQObject empty{0x1000001, 0, nullptr};
        SQVec_Resize_140B241F0(self->m_metamethods, 19, empty);
    }

    SQObjectPtrVec* syss = static_cast<SQObjectPtrVec*>(self->AllocObj(sizeof(SQObjectPtrVec)));
    self->m_systemstrings = syss;
    syss->Init(self->m_context);

    SQObjectPtrVec* types = static_cast<SQObjectPtrVec*>(self->AllocObj(sizeof(SQObjectPtrVec)));
    self->m_types = types;
    types->Init(self->m_context);

    self->m_metamethodsmap = SQTable_Alloc_140B1D370(self, 18, self->m_context);
    self->m_registry = SQTable_Alloc_140B1D370(self, 0, self->m_context);
    SQSharedState_InitExtra_140B2FBF0(self, self->m_extra_40e8);
    self->m_table_4158 = SQTable_Alloc_140B1D370(self, 0, self->m_context);
    self->m_unk_4180 = nullptr;
    self->m_table_41c0 = SQTable_Alloc_140B1D370(self, 0, self->m_context);
    self->m_table_41d0 = SQTable_Alloc_140B1D370(self, 0, self->m_context);
    self->m_table_41e0 = SQTable_Alloc_140B1D370(self, 0, self->m_context);

    PushTypeName(self, "null");
    PushTypeName(self, "table");
    PushTypeName(self, "array");
    PushTypeName(self, "closure");
    PushTypeName(self, "string");
    PushTypeName(self, "userdata");
    PushTypeName(self, "integer");
    PushTypeName(self, "float");
    PushTypeName(self, "userpointer");
    PushTypeName(self, "function");
    PushTypeName(self, "thread");
    PushTypeName(self, "class");
    PushTypeName(self, "instance");
    PushTypeName(self, "bool");

    SetMetaMethod(self, "_typeof", 8);
    SetMetaMethod(self, "_tostring", 15);
    self->m_constructoridx = MakeStr(self, "constructor");

    self->m_refs_table = SQTable_Alloc_140B1D370(self, 0, self->m_context);
    self->m_table_4278 = SQTable_Alloc_140B1D370(self, 0, self->m_context);
    self->m_consts = SQArray_Alloc_140B1D460(self, 0);

    self->m_delegates[0] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141724D90);
    self->m_delegates[1] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_1417249D0);
    self->m_delegates[2] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141725260);
    self->m_delegates[3] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141724430);
    self->m_delegates[4] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141724340);
    self->m_delegates[5] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141725750);
    self->m_delegates[6] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141725170);
    self->m_delegates[7] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_1417255E0);
    self->m_delegates[8] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141725420);
    self->m_delegates[9] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141724F00);
    self->m_delegates[10] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141725050);
    self->m_delegates[11] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141724570);
    self->m_delegates[12] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141725120);

    self->m_wait = MakeStr(self, "Wait");
    self->m_spinoff_wait = MakeStr(self, "SpinOffAndWaitFor");
    self->m_spinoff_wait_solo = MakeStr(self, "SpinOffAndWaitForSolo");
    self->m_spinoff = MakeStr(self, "SpinOff");
    self->m_spinoff_delayed = MakeStr(self, "SpinOffDelayed");
}
} // namespace ag_u0

// --- Merged from particle_ops_ltcg_10.cpp ---
namespace ag_u1 {
// Source Engine particle and entity V_stricmp callers (LTCG callee preservation).

namespace
{
struct Vec3
{
    float x;
    float y;
    float z;
};

struct DirtyFlagTable
{
    u8  pad_00[0x40];
    s16 flags[1];
};

struct GlobalVars
{
    u8  pad_00[0x78];
    u8* world78;
};

struct BaseEnt
{
    u8          pad_00[0x58];
    s16         edictIdx58;
    u8          pad_5a[0x1e];
    const char* className78;
    u8          pad_80[0xa98];
    u8          colorB18[3];
};

struct StudioHdrWrap
{
    void* pad_00;
    u8*   hdr;
};
} // namespace

static volatile u64 g_vstrPartSink;

extern "C" void __fastcall sub_1411bd6d0(void* dst, const void* src, size_t n);

// Match V_stricmp volatile register footprint (preserves r11 under LTCG).
static DECOMP_NOINLINE s32 sub_140466d30(const char* a, const char* b)
{
    const u8* p1 = reinterpret_cast<const u8*>(a);
    const u8* p2 = reinterpret_cast<const u8*>(b);
    for (;;)
    {
        s32 c1 = *p1;
        s32 c2 = *p2;
        if (c1 == c2)
        {
            if (c1 == 0)
                return 0;
        }
        else
        {
            if (c2 == 0)
                return c1 - c2;
            s32 l1 = (static_cast<u32>(c1 - 'A') <= 25u) ? (c1 + 32) : c1;
            s32 l2 = (static_cast<u32>(c2 - 'A') <= 25u) ? (c2 + 32) : c2;
            if (l1 != l2)
                return l1 - l2;
        }
        ++p1;
        ++p2;
    }
}

// Match color-string parser dead second param and clobbered volatile registers.
static DECOMP_NOINLINE void sub_14047d7f0(u8* outColor, s32 /*unused*/, const char* str)
{
    char buf[0x80];
    sub_1411bd6d0(buf, str, 0x80);
    g_vstrPartSink += static_cast<u64>(buf[0]) + reinterpret_cast<u64>(outColor);
}

extern "C" {
extern GlobalVars* g_pGlobals_14d4ec368;
extern const char* g_Names_1414d9e00[13];
extern const char  g_EmptyStr_141324120[];

void __fastcall sub_140d02300(BaseEnt* ent, const Vec3* angles);
void __fastcall sub_1408ddb70(const char* msg);
bool __fastcall shared_vfunc_b5b2e0(BaseEnt* self, const char* key, const char* val);
}

extern "C" __declspec(dllexport) void __keep_ag_w4d_part_vstr_ltcg(const char* a, const char* b, u8* c, s32 n)
{
    g_vstrPartSink += static_cast<u64>(sub_140466d30(a, b));
    sub_14047d7f0(c, n, a);
}

static FORCEINLINE void MarkDirty(BaseEnt* ent)
{
    s16 idx = ent->edictIdx58;
    if (idx != -1)
        _InterlockedOr16(&reinterpret_cast<DirtyFlagTable*>(g_pGlobals_14d4ec368->world78)->flags[idx], 0x200);
}

// @decomp va=0x140bc1340 symbol=sub_140bc1340 status=cleaned name=sub_140bc1340 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140bc1340(const char* name)
{
    if (name[0] == 0)
        return -1;
    for (s32 i = 0; i < 13; ++i)
    {
        if (sub_140466d30(g_Names_1414d9e00[i], name) == 0)
            return i;
    }
    return -1;
}

// @decomp va=0x140b41b10 symbol=sub_140b41b10 status=cleaned name=sub_140b41b10 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140b41b10(StudioHdrWrap* wrap, const char* name)
{
    u8* hdr = wrap->hdr;
    s32 count = *reinterpret_cast<s32*>(hdr + 0xec);
    for (s32 i = 0; i < count; ++i)
    {
        u8* entry = hdr + *reinterpret_cast<s32*>(hdr + 0xf0) + i * 0x10;
        if (sub_140466d30(name, reinterpret_cast<const char*>(entry + *reinterpret_cast<s32*>(entry))) == 0)
            return i;
    }
    return -1;
}

// @decomp va=0x140b41eb0 symbol=sub_140b41eb0 status=cleaned name=sub_140b41eb0 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140b41eb0(StudioHdrWrap* wrap, const char* name)
{
    if (!wrap)
        return -1;
    u8* hdr = wrap->hdr;
    s32 count = *reinterpret_cast<s32*>(hdr + 0xb0);
    for (s32 i = 0; i < count; ++i)
    {
        u8* entry = hdr + *reinterpret_cast<s32*>(hdr + 0xb4) + i * 0x0c;
        if (entry && sub_140466d30(reinterpret_cast<const char*>(entry + *reinterpret_cast<s32*>(entry)), name) == 0)
            return i;
    }
    return -1;
}

// @decomp va=0x140b82b40 symbol=sub_140b82b40 status=cleaned name=sub_140b82b40 subsys=particles
extern "C" DECOMP_NOINLINE void sub_140b82b40(BaseEnt* ent, s32 cp, const Vec3* angles)
{
    if (!ent || sub_140466d30(ent->className78 ? ent->className78 : g_EmptyStr_141324120, "info_particle_system") != 0)
    {
        sub_1408ddb70("Entity is not a particle system");
        return;
    }
    if (cp == 0)
    {
        Vec3 a;
        a.x = angles->x;
        a.y = angles->y;
        a.z = angles->z;
        sub_140d02300(ent, &a);
        return;
    }
    sub_1408ddb70("Can only set angles for control point 0 for server effects (networking optimization)");
}

// @decomp va=0x140b6fb50 symbol=CBeam_vfunc_27 status=cleaned name=CBeam::vfunc_27 subsys=particles
extern "C" DECOMP_NOINLINE bool CBeam_vfunc_27(BaseEnt* self, const char* key, const char* val)
{
    if (sub_140466d30(key, "rendercolorFriendly") == 0)
    {
        u8 col[16];
        sub_14047d7f0(col, 4, val);
        if (self->colorB18[0] != col[0])
        {
            MarkDirty(self);
            self->colorB18[0] = col[0];
        }
        if (self->colorB18[1] != col[4])
        {
            MarkDirty(self);
            self->colorB18[1] = col[4];
        }
        if (self->colorB18[2] != col[8])
        {
            MarkDirty(self);
            self->colorB18[2] = col[8];
        }
        return true;
    }
    return shared_vfunc_b5b2e0(self, key, val);
}
} // namespace ag_u1

// --- Merged from particle_ops_ltcg_11.cpp ---
namespace ag_u2 {
// Source Engine Squirrel VM / particles: IMemAlloc-backed container and node helpers.

namespace
{
struct IMemAlloc_w4j
{
    void* (__fastcall** vtbl)(IMemAlloc_w4j*, ...);
};

struct SQRefObj
{
    void** vtbl;
    u32    refCount;
};

struct SQObject
{
    u32 type;
    u32 pad04;
    union
    {
        SQRefObj* ref;
        u64       raw;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct SQVecBase
{
    s32   bucket;
    u32   pad04;
    void* data;
    u32   size;
    u32   capacity;
};
} // namespace

extern "C" {
extern IMemAlloc_w4j* g_pMemAlloc_14d40b538;
extern size_t         g_memTotal_14d4f38f8;
extern size_t         g_memBuckets_14d4f3900[];
extern void*          g_vtbl_1414d5fa0[];
extern void*          g_vtbl_1414d5fb8[];
IMemAlloc_w4j* __fastcall CreateGlobalMemAlloc_140462930();
}

static FORCEINLINE IMemAlloc_w4j* GetMemAlloc_w4j()
{
    IMemAlloc_w4j* m = g_pMemAlloc_14d40b538;
    if (!m)
    {
        m = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14d40b538 = m;
    }
    return m;
}

static FORCEINLINE void* MemAlloc_w4j(size_t bytes)
{
    IMemAlloc_w4j* m = GetMemAlloc_w4j();
    typedef void* (__fastcall* AllocFn)(IMemAlloc_w4j*, size_t);
    return reinterpret_cast<AllocFn>(m->vtbl[1])(m, bytes);
}

static FORCEINLINE void MemFree_w4j(void* ptr)
{
    IMemAlloc_w4j* m = GetMemAlloc_w4j();
    typedef void (__fastcall* FreeFn)(IMemAlloc_w4j*, void*);
    reinterpret_cast<FreeFn>(m->vtbl[5])(m, ptr);
}

static FORCEINLINE void* SQVmMalloc_w4j(s32 bucket, size_t bytes)
{
    g_memBuckets_14d4f3900[bucket] += bytes;
    void* p = MemAlloc_w4j(bytes);
    g_memTotal_14d4f38f8 += bytes;
    return p;
}

static FORCEINLINE void SQVmFree_w4j(s32 bucket, void* ptr, u32 bytes)
{
    g_memBuckets_14d4f3900[bucket] -= bytes;
    g_memTotal_14d4f38f8 -= bytes;
    MemFree_w4j(ptr);
}

// @decomp va=0x140b2d610 symbol=SQGetOrAlloc38_140B2D610 status=cleaned name=sub_140b2d610 subsys=particles
extern "C" DECOMP_NOINLINE u8* SQGetOrAlloc38_140B2D610(u8* self, s32 id)
{
    if (*reinterpret_cast<u8**>(self + 0x10) == nullptr)
    {
        u8* p = static_cast<u8*>(SQVmMalloc_w4j(*reinterpret_cast<s32*>(self + 0x18), 0x38));
        *reinterpret_cast<u8**>(self + 0x10) = p;
        *reinterpret_cast<s32*>(p + 0x18) = *reinterpret_cast<s32*>(self + 0x18);
        *reinterpret_cast<u32*>(p + 0x08) = 0;
        *reinterpret_cast<void**>(p) = g_vtbl_1414d5fa0;
        *reinterpret_cast<u64*>(p + 0x10) = 0;
        *reinterpret_cast<s32*>((*reinterpret_cast<u8**>(self + 0x10)) + 0x28) = id;
        *reinterpret_cast<s32*>((*reinterpret_cast<u8**>(self + 0x10)) + 0x2c) = 0;
        *reinterpret_cast<u8**>((*reinterpret_cast<u8**>(self + 0x10)) + 0x30) = self;
    }
    return *reinterpret_cast<u8**>(self + 0x10);
}

// @decomp va=0x140b35bd0 symbol=SQVecFree4_140B35BD0 status=cleaned name=sub_140b35bd0 subsys=particles
extern "C" DECOMP_NOINLINE void SQVecFree4_140B35BD0(SQVecBase* self)
{
    if (self->capacity != 0)
    {
        SQVmFree_w4j(self->bucket, self->data, self->capacity * 4u);
        self->data = nullptr;
        self->size = 0;
        self->capacity = 0;
    }
}

// @decomp va=0x140b35b60 symbol=SQVecFree16_140B35B60 status=cleaned name=sub_140b35b60 subsys=particles
extern "C" DECOMP_NOINLINE void SQVecFree16_140B35B60(SQVecBase* self)
{
    if (self->capacity != 0)
    {
        SQVmFree_w4j(self->bucket, self->data, self->capacity * 16u);
        self->data = nullptr;
        self->size = 0;
        self->capacity = 0;
    }
}

// @decomp va=0x140b2b9f0 symbol=SQAllocNode78_140B2B9F0 status=cleaned name=sub_140b2b9f0 subsys=particles
extern "C" DECOMP_NOINLINE u8* SQAllocNode78_140B2B9F0(u8* owner, SQObject* val)
{
    g_memBuckets_14d4f3900[*reinterpret_cast<s32*>(owner + 0x4430)] += 0x78;
    u8* p = static_cast<u8*>(MemAlloc_w4j(0x78));
    s32 b = *reinterpret_cast<s32*>(owner + 0x4430);
    g_memTotal_14d4f38f8 += 0x78;
    *reinterpret_cast<u32*>(p + 0x08) = 0;
    *reinterpret_cast<u64*>(p + 0x10) = 0;
    *reinterpret_cast<s32*>(p + 0x18) = b;
    *reinterpret_cast<void**>(p) = g_vtbl_1414d5fb8;
    *reinterpret_cast<u64*>(p + 0x40) = 0x1000001ULL;
    *reinterpret_cast<u64*>(p + 0x48) = 0;
    *reinterpret_cast<u64*>(p + 0x50) = 0x1000001ULL;
    *reinterpret_cast<u64*>(p + 0x58) = 0;
    *reinterpret_cast<s32*>(p + 0x60) = b;
    *reinterpret_cast<u64*>(p + 0x68) = 0;
    *reinterpret_cast<u64*>(p + 0x70) = 0;
    if (val->type & 0x08000000u)
        ++val->ref->refCount;
    SQObject* dst = reinterpret_cast<SQObject*>(p + 0x50);
    if (dst->type & 0x08000000u)
    {
        SQRefObj* oldRef = dst->ref;
        *dst = *val;
        if (--oldRef->refCount == 0)
        {
            typedef void (__fastcall* ReleaseFn)(SQRefObj*);
            reinterpret_cast<ReleaseFn>(oldRef->vtbl[1])(oldRef);
        }
    }
    else
    {
        *dst = *val;
    }
    *reinterpret_cast<u64*>(p + 0x28) = 0;
    *reinterpret_cast<u64*>(p + 0x30) = 0;
    *reinterpret_cast<void**>(p + 0x38) = owner;
    u8* head = *reinterpret_cast<u8**>(owner + 0x4288);
    *reinterpret_cast<u8**>(p + 0x28) = head;
    head = *reinterpret_cast<u8**>(owner + 0x4288);
    if (head)
        *reinterpret_cast<u8**>(head + 0x30) = p;
    *reinterpret_cast<u8**>(owner + 0x4288) = p;
    return p;
}
} // namespace ag_u2

// --- Merged from particle_ops_ltcg_12.cpp ---
namespace ag_u3 {
// Source Engine Squirrel VM: struct finalizer and array append helpers.

namespace
{
struct SQRefObj
{
    void** vtbl;
    u32    refCount;
    void*  weakRef;
};

struct SQObject
{
    u32 type;
    u32 pad04;
    union
    {
        SQRefObj* ref;
        u64       raw;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct SQArray
{
    void**    vtbl;       // +0x00
    u32       refCount;   // +0x08
    u32       pad0c;      // +0x0c
    u8*       weakRef;    // +0x10
    u8        pad18[0x10];
    SQArray*  next;       // +0x28
    SQArray*  prev;       // +0x30
    u8*       owner;      // +0x38
    s32       context;    // +0x40
    u32       pad44;      // +0x44
    SQObject* vals;       // +0x48
    u32       size;       // +0x50
    u32       allocated;  // +0x54
};
static_assert(offsetof(SQArray, vals) == 0x48, "SQArray::vals");
static_assert(sizeof(SQArray) == 0x58, "SQArray size");
} // namespace

extern "C" {
extern SQObject g_globalObj_142348b20;
void* __fastcall SQVecRealloc_14108d990(void* ptr, u32 oldBytes, u32 newBytes, s32 context);
void* __fastcall SQTableInsert_140b34650(void* tbl, SQObject* key, u8* outPair, u8* hint, bool flag);
void __fastcall SQPop_1410617d0(void* vm);
void __fastcall ElemDtor_140b0c2f0(void* elem);
void __fastcall OperatorDelete_14117fcf0(void* ptr, size_t size);
}

static FORCEINLINE void SQReleaseRef_sq(SQRefObj* r)
{
    if (--r->refCount == 0)
    {
        typedef void (__fastcall* ReleaseFn)(SQRefObj*);
        reinterpret_cast<ReleaseFn>(r->vtbl[1])(r);
    }
}

static FORCEINLINE void SQObjRelease_sq(SQObject* o)
{
    if (o->type & 0x08000000u)
        SQReleaseRef_sq(o->ref);
}

static FORCEINLINE void SQObjAssign_sq(SQObject* dst, const SQObject* src)
{
    if (src->type & 0x08000000u)
        ++src->ref->refCount;
    if (dst->type & 0x08000000u)
    {
        SQRefObj* old = dst->ref;
        *dst = *src;
        SQReleaseRef_sq(old);
    }
    else
    {
        *dst = *src;
    }
}

static FORCEINLINE void SQObjNull_sq(SQObject* o)
{
    u32 isRef = o->type & 0x08000000u;
    o->type = 0x1000001u;
    o->pad04 = 0;
    if (isRef)
    {
        SQRefObj* r = o->ref;
        o->raw = 0;
        SQReleaseRef_sq(r);
    }
    else
    {
        o->raw = 0;
    }
}

// @decomp va=0x140b36650 symbol=SQStructDef_Finalize status=cleaned name=SQStructDef::Finalize subsys=particles
extern "C" DECOMP_NOINLINE void SQStructDef_Finalize(u8* self)
{
    *reinterpret_cast<u32*>(self + 0x60) = 0;
    SQObjNull_sq(reinterpret_cast<SQObject*>(self + 0x68));
}

// @decomp va=0x140b2b920 symbol=SQArray_Append_140B2B920 status=cleaned name=sub_140b2b920 subsys=particles
extern "C" DECOMP_NOINLINE void SQArray_Append_140B2B920(SQArray* arr, const SQObject* val)
{
    SQObject copy = *val;
    if (copy.type & 0x08000000u)
        ++copy.ref->refCount;
    if (arr->allocated <= arr->size)
    {
        u32 newAlloc = (arr->size * 2) ? (arr->size * 2) : 4;
        arr->vals = static_cast<SQObject*>(SQVecRealloc_14108d990(arr->vals, arr->allocated * 16u, newAlloc * 16u, arr->context));
        arr->allocated = newAlloc;
    }
    SQObject* dst = &arr->vals[arr->size++];
    *dst = copy;
    if (dst->type & 0x08000000u)
        ++dst->ref->refCount;
    SQObjRelease_sq(&copy);
}

// @decomp va=0x140b25360 symbol=SQPopSaveState_140B25360 status=cleaned name=sub_140b25360 subsys=particles
extern "C" DECOMP_NOINLINE void SQPopSaveState_140B25360(u8* ctx, u8* vm, SQObject* out)
{
    *out = *reinterpret_cast<SQObject*>(vm + 0x100);
    if (out->type & 0x08000000u)
    {
        u8* tbl = *reinterpret_cast<u8**>(vm + 0x60) + 0x4050;
        u8 pair[8];
        u8 hint[8];
        u8* entry = static_cast<u8*>(SQTableInsert_140b34650(tbl, out, hint, pair, true));
        ++*reinterpret_cast<u32*>(entry + 0x10);
    }
    u32 top = (*reinterpret_cast<u32*>(vm + 0x78))++;
    SQObjAssign_sq(*reinterpret_cast<SQObject**>(vm + 0x88) + top, &g_globalObj_142348b20);
    SQPop_1410617d0(vm);
    *reinterpret_cast<u8*>(*reinterpret_cast<u8**>(*reinterpret_cast<u8**>(ctx + 0xa10) + 0x68)) = 0;
    *reinterpret_cast<u8*>(*reinterpret_cast<u8**>(*reinterpret_cast<u8**>(ctx + 0xa10) + 0x70)) = 0;
}

// @decomp va=0x140b12a70 symbol=PathSegArray_VecDtor_140B12A70 status=cleaned name=sub_140b12a70 subsys=particles
extern "C" DECOMP_NOINLINE void* PathSegArray_VecDtor_140B12A70(u8* self)
{
    u64* hdr = reinterpret_cast<u64*>(self - 8);
    u64 count = *hdr;
    u8* cur = self + count * 0x70;
    while (count != 0)
    {
        --count;
        cur -= 0x70;
        ElemDtor_140b0c2f0(cur + 0x50);
    }
    OperatorDelete_14117fcf0(hdr, (*hdr) * 0x70 + 8);
    return hdr;
}
} // namespace ag_u3

// --- Merged from particle_ops_ltcg_13.cpp ---
namespace ag_u4 {
// Source Engine particles: CCollisionProperty::vfunc_27 (bitfield + LTCG rdx-clobber stub).

namespace
{
struct CollProp_27
{
    u8  pad00[0x08];
    u8* ent;
    u8  pad10[0x18];
    u32 padBits : 8;
    u32 isAttached : 1;
    u32 restBits : 23;
};
} // namespace

static volatile u64 g_coll27Sink[4];

extern "C" {
void* __fastcall sub_140b72d70(u8* coll, void* out);
}

static DECOMP_NOINLINE u8* __fastcall sub_140b5e5f0(u8* ent)
{
    u64 a = reinterpret_cast<u64>(ent);
    u64 b = a ^ 0x123456789abcdef0ULL;
    u64 c = b * 3 + a;
    u64 d = (c >> 7) ^ b;
    g_coll27Sink[0] = b;
    g_coll27Sink[1] = c;
    g_coll27Sink[2] = d;
    g_coll27Sink[3] = a + d;
    return reinterpret_cast<u8*>(c ^ d);
}

// @decomp va=0x140b72640 symbol=CCollisionProperty_vfunc_27 status=cleaned name=CCollisionProperty::vfunc_27 subsys=particles
extern "C" DECOMP_NOINLINE void* CCollisionProperty_vfunc_27(CollProp_27* self, void* out)
{
    if (static_cast<bool>(self->isAttached))
    {
        u8* p = sub_140b5e5f0(self->ent);
        if (p)
            return sub_140b72d70(p + 0x328, out);
    }
    return nullptr;
}

extern "C" __declspec(dllexport) u8* __keep_ag_w4k_coll27(u8* e)
{
    return sub_140b5e5f0(e);
}
} // namespace ag_u4

// --- Merged from particle_ops_ltcg_14.cpp ---
namespace ag_u5 {
// Source Engine particles: FindTeammatesForPlayers Squirrel wrapper.

namespace
{
struct SQVal_ft
{
    u32 type;
    u32 pad_04;
    u64 u;
};
static_assert(sizeof(SQVal_ft) == 0x10, "SQVal_ft size");

struct SQSharedState_ft
{
    u8    pad_00[0x4428];
    void* errCtx;
    u8    pad_4430[0x08];
    s32   errFlag;
};

struct SQVM_ft
{
    u8                pad_00[0x58];
    SQVal_ft*         stackBase;
    SQSharedState_ft* sharedState;
};
} // namespace

static volatile u64 g_sqFtSink_k7;

static DECOMP_NOINLINE void* sub_141056980(SQVM_ft* /*vm*/, SQVal_ft* val, void* typeDesc)
{
    if (!val)
    {
        if (static_cast<s32>(g_sqFtSink_k7) < 1)
            g_sqFtSink_k7 = g_sqFtSink_k7 + 1;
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

static DECOMP_NOINLINE void __fastcall sub_140bb6350(SQVM_ft* vm, void* /*unused*/, void* buf)
{
    g_sqFtSink_k7 = reinterpret_cast<u64>(vm) + reinterpret_cast<u64>(buf);
}

extern "C" {
extern void* g_SQTypeEnt_1423a29d0;
void __fastcall Warning_1408ddb70(const char* msg);
void __fastcall SQErr_141055b50(void* errCtx, SQVM_ft* vm);
}

// @decomp va=0x140bc37b0 symbol=SQ_FindTeammatesForPlayers status=cleaned name=sub_140bc37b0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_FindTeammatesForPlayers(SQVM_ft* vm)
{
    SQVal_ft* arg = &vm->stackBase[1];
    switch (arg->type)
    {
    case 0x8000040u:
    {
        u8 buf[0x100];
        sub_140bb6350(vm, nullptr, buf);
        break;
    }
    case 0xa008000u:
    case 0xa400000u:
    {
        SQVal_ft copy = *arg;
        if (!sub_141056980(nullptr, &copy, &g_SQTypeEnt_1423a29d0))
            Warning_1408ddb70("you passed in an instance of something that isn't an entity");
        break;
    }
    default:
        Warning_1408ddb70("Invalid parameter to FindTeammatesForPlayers - must be a valid player or array of players");
        break;
    }
    SQSharedState_ft* ss = vm->sharedState;
    if (ss->errFlag == 0)
        return 0;
    SQErr_141055b50(ss->errCtx, vm);
    return -1;
}

extern "C" __declspec(dllexport) void* __keep_ag_w4k_sq_ft(SQVM_ft* vm, SQVal_ft* v, void* t, void* b)
{
    sub_140bb6350(vm, t, b);
    return sub_141056980(vm, v, t);
}
} // namespace ag_u5

// --- Merged from particle_ops_ltcg_15.cpp ---
namespace ag_u6 {
// Source Engine particles: fade trigger wrapper under LTCG.

struct FadeCvar_w4l
{
    u8 pad00[0x68];
    f32 floatVal; // +0x68
};

struct FadeObj_w4l
{
    u8 pad00[0x10];
    u8 sub10[0x20]; // +0x10
    f32 weight;     // +0x30
};

extern FadeCvar_w4l* g_pFadeCvar_142394ab8; // 0x142394ab8
extern "C" void __fastcall Fade_Commit_140b76e70(FadeObj_w4l* self, f32 target, s32 a, s32 b, s32 z, u8 flag, f32 dur);

static DECOMP_NOINLINE void __fastcall Fade_Blend_Stub_w4l(FadeObj_w4l* self, void* dst, s32 srcAlpha, s32 dstAlpha, s32 deadZ, u8 deadFlag, f32 dur)
{
    (void)deadZ;
    (void)deadFlag;
    Fade_Commit_140b76e70(self, dur, srcAlpha, dstAlpha, (s32)(size_t)dst, 0, dur);
}

extern "C" __declspec(dllexport) void __fastcall Keep_Fade_Blend_w4l(FadeObj_w4l* self, void* dst, s32 srcAlpha, s32 dstAlpha, f32 dur)
{
    Fade_Blend_Stub_w4l(self, dst, srcAlpha, dstAlpha, 0, 0, dur);
}

// @decomp va=0x140b37d60 symbol=Particles_ApplyFade_140B37D60 status=cleaned name=sub_140b37d60 subsys=particles
extern "C" __declspec(dllexport) DECOMP_NOINLINE void __fastcall Particles_ApplyFade_140B37D60(FadeObj_w4l* self, void* arg)
{
    f32 dur = g_pFadeCvar_142394ab8->floatVal;
    Fade_Blend_Stub_w4l(self, self->sub10, 0, 0xff, 0, 0, dur);
    if (self->weight < 1.0f)
        Fade_Blend_Stub_w4l(reinterpret_cast<FadeObj_w4l*>(self->sub10), arg, 0xff, 0, 0, 0, dur);
    Fade_Commit_140b76e70(self, 2.0f, 0, 0xff, 0, 1, dur);
}
} // namespace ag_u6

// --- Merged from particle_ops_ltcg_16.cpp ---
namespace ag_u7 {
// Source Engine particles: target flag check helper.

namespace AgW4lTargetFlagLtcg
{
struct EntInfo_48
{
    void* m_pEntity;
    s32   m_SerialNumber;
    u8    pad0C[0x24];
};
static_assert(sizeof(EntInfo_48) == 0x30, "EntInfo_48 size");

struct Obj_bfd
{
    u8 pad00[0xDC0];
    u8 bDC0;
};

struct Owner_bfd
{
    u8 pad00[0x633C];
    u32 m_hTarget633C;
    u8 pad6340[0x5D4];
    s32 m_nState6914;
};

extern "C" EntInfo_48 g_EntList_14241F1A8[];
extern "C" u8 sub_140b550f0(void* self);

static FORCEINLINE void* EntGetRaw_bfd(u32 raw)
{
    if (raw == 0xFFFFFFFFu)
        return nullptr;
    EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(raw)];
    if (info->m_SerialNumber == static_cast<s32>(raw >> 16))
        return info->m_pEntity;
    return nullptr;
}
} // namespace AgW4lTargetFlagLtcg

using namespace AgW4lTargetFlagLtcg;

// @decomp va=0x140bfd270 symbol=CheckTargetFlag_140BFD270 status=cleaned name=sub_140bfd270 subsys=particles
extern "C" DECOMP_NOINLINE bool CheckTargetFlag_140BFD270(Owner_bfd* self)
{
    if (self->m_nState6914 != 1)
        return false;
    if (sub_140b550f0(self) != 3)
        return false;
    return static_cast<Obj_bfd*>(EntGetRaw_bfd(self->m_hTarget633C))->bDC0 != 0;
}
} // namespace ag_u7
