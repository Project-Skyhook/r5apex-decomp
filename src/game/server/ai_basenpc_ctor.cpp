// @decomp-flags /fp:precise
// Source Engine: CAI_BaseNPC constructor.
#include <intrin.h>
#include <string.h>
#include <new>
#include <stddef.h>
#include "tier0/platform.h"

namespace
{
struct Vec3
{
    float x, y, z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float a, float b, float c) : x(a), y(b), z(c) {}
};

struct Quat
{
    float x, y, z, w;
};

struct CriticalSection
{
    void* debugInfo;
    s32 lockCount;
    s32 recursionCount;
    void* owningThread;
    void* lockSemaphore;
    u64 spinCount;
};

struct EdictState { byte pad[0x40]; s16 flags[32768]; };

struct ServerEdicts
{
    byte pad[0x78];
    EdictState* edicts;
};

extern "C" ServerEdicts* g_pServer_14D4EC368;

struct ConVarData
{
    byte pad[0x58];
    const char* strVal;
};

struct ConVarRef
{
    byte pad0[0x18];
    u32 flags;
    byte pad1[0x0c];
    ConVarData* parent;
};

struct AIList
{
    void** mem;
    s64 allocCount;
    s64 growSize;
    s32 count;
};

struct Allocator
{
    void** vtable;
};

// Factory allocations are zero-filled before construction. The smallest
// (0x140f35710) clears 0x6650 bytes. Network updates at 0x64b0, 0x5b40 and
// 0x5b44 therefore compare against initialized storage even in derived NPCs.
struct alignas(8) NPC
{
    byte pad0000[0x234];
    u32 flags234;
    byte pad0238[0xea0 - 0x238];
    float scaleX, scaleY;
    byte pad0EA8[0xff4 - 0xea8];
    float scale;
    byte pad0FF8[0x15e4 - 0xff8];
    float interval;
    byte pad15E8[0x6650 - 0x15e8];

    FORCEINLINE byte* Data() { return reinterpret_cast<byte*>(this); }
    FORCEINLINE const byte* Data() const { return reinterpret_cast<const byte*>(this); }

    template<class T> FORCEINLINE T Load(int off) const
    {
        T value;
        memcpy(&value, Data() + off, sizeof(value));
        return value;
    }

    // Some adjacent scalar fields are cleared together at packed offsets.
    // Copy the value representation to avoid forming misaligned references.
    template<class T> FORCEINLINE void Store(int off, T value)
    {
        memcpy(Data() + off, &value, sizeof(value));
    }

    // Construct individual naturally aligned members in the reserved storage.
    template<class T> FORCEINLINE void Init(int off, T value)
    {
        new (Data() + off) T(value);
    }
    FORCEINLINE void NetworkStateChanged()
    {
        s16 idx = Load<s16>(0x58);
        if (idx != -1)
        {
            _InterlockedOr16(&g_pServer_14D4EC368->edicts->flags[idx], 0x200);
        }
    }
    FORCEINLINE void SetNetFloat(float& field, float value)
    {
        if (field != value)
        {
            NetworkStateChanged();
            field = value;
        }
    }
    template<class T> FORCEINLINE void SetNetVar(int off, T val)
    {
        if (Load<T>(off) != val)
        {
            NetworkStateChanged();
            Store<T>(off, val);
        }
    }
};
static_assert(offsetof(NPC, flags234) == 0x234, "NPC flags");
static_assert(offsetof(NPC, scaleX) == 0xea0 && offsetof(NPC, scaleY) == 0xea4, "NPC scale pair");
static_assert(offsetof(NPC, scale) == 0xff4 && offsetof(NPC, interval) == 0x15e4, "NPC network floats");
static_assert(sizeof(NPC) == 0x6650, "NPC storage size");
static_assert(0x6620 + sizeof(CriticalSection) <= sizeof(NPC), "NPC critical section");

struct TimerEntry
{
    const byte* vtable;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
    s32 f18;
    u32 f1c;
    u64 f20;
};
static_assert(sizeof(TimerEntry) == 0x28, "TimerEntry size");

extern "C"
{
    __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(CriticalSection*, u32);
    __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection*);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection*);

    void BaseInit_140CD4970(byte*);
    Allocator* GetAllocator_140462930();
    const char* InternString_14047BDA0(void*, const char*);
    int VecAddToTail_1401E97E0(AIList*, void* const*);
    int ScriptCall_141055BF0(void*, void*, void*, int, void*, void*);
    void Error_1408DDB70(const char*, ...);
    void ExpandRotation_14042E410(const void*, void*);
    void Refresh_140D649B0(NPC*);
    char* strncpy_1411BD6D0(char*, const char*, size_t);
    void InitState_140B72690(void*, int);
    void SetCollisionFlags_140B72A90(u8*, unsigned);
    void SetEnemy_140EA3E40(NPC*, void*, bool);
    bool SetEntityTeam_140CFC820(NPC*, int);
    void SetMovement_140CFA4A0(u8*, int, int);
    void UpdateCollision_140B73330(void*, const Vec3*, const Vec3*);

    extern Allocator* g_pMemAlloc_14D40B538;
    extern ConVarRef g_ConVar_1427BE970;
    extern byte g_StringPool_1657893A8[];
    extern CriticalSection g_AIListLock_165789460;
    extern AIList g_AIList_1657894A8;
    extern float g_flAIBudgetTime_14D4ECF98;
    extern u32 g_nAIBudget0_14D4ECF84;
    extern u32 g_nAIBudget1_14D4ECFC4;
    extern void* g_pAIScriptFn_141729428;
    extern void* g_pScriptVM_14D4EA680;
    extern Vec3 g_vecInvalid_141F06DE0;
    extern Quat g_quatIdentity_141F06DA0;
    extern float g_flDefaultInterval_14172BC60;
    extern u8 g_bFragDroneDefault_14D4EBF4D;

    extern const byte VTable_1415983F8[];
    extern const byte VTable_141592788[];
    extern const byte VTable_141596DB8[];
    extern const byte VTable_1414DA970[];
    extern const byte VTable_14159AE88[];
    extern const byte VTable_141596E78[];
    extern const byte VTable_1414EFA10[];
    extern const byte VTable_1414EB460[];
    extern const byte VTable_141595AA8[];
    extern const byte VTable_1413AA328[];
}

static FORCEINLINE void SetInvalidIndex(NPC* self, int off)
{
    self->Store<u32>(off, ~0u);
}

static FORCEINLINE void SetInvalidPair(NPC* self, int off)
{
    SetInvalidIndex(self, off);
    SetInvalidIndex(self, off + 4);
}

static FORCEINLINE void InitVec3Checked(void* p)
{
    if (p)
    {
        memset(p, 0, sizeof(Vec3));
    }
}

static FORCEINLINE void SubStateChanged(NPC* self, int fieldOff)
{
    byte* fld = (self->Data() + fieldOff);
    byte* sub = fld - (fieldOff - 0xe38);
    void** methods;
    memcpy(&methods, sub, sizeof(methods));
    reinterpret_cast<void (*)(void*, void*)>(methods[0])(sub, fld);
}

static FORCEINLINE void InitTimer(NPC* self, int off, const byte* vt)
{
    self->Init<u32>(off + 0x08, 0);
    SetInvalidIndex(self, off + 0x18);
    self->Init<u32>(off + 0x1c, 0);
    self->Init<const byte*>(off, vt);
}

static FORCEINLINE float QuietNaN()
{
    const u32 bits = 0x7fc00000u;
    float result;
    memcpy(&result, &bits, sizeof(result));
    return result;
}

static FORCEINLINE const char* PoolString(const char* s)
{
    if (!s || !*s)
        return nullptr;
    const char* p = InternString_14047BDA0(g_StringPool_1657893A8, s);
    return (p && *p) ? p : nullptr;
}
}

// @decomp va=0x140eb7120 symbol=AI_BaseNPC_Ctor_140EB7120 status=cleaned name=CAI_BaseNPC::CAI_BaseNPC subsys=ai_and_nav
extern "C" DECOMP_NOINLINE NPC* AI_BaseNPC_Ctor_140EB7120(NPC* self)
{
    BaseInit_140CD4970(reinterpret_cast<byte*>(self));
    self->Init<const byte*>(0x0, VTable_1415983F8);
    self->Init<const byte*>(0x5960, VTable_141592788);
    self->Init<const byte*>(0x5968, VTable_141596DB8);

    self->Store<u64>(0x5a08, 0);
    self->Store<u64>(0x5a10, 0);
    self->Store<u64>(0x5a18, 0);
    self->Store<u64>(0x5a20, 0);
    self->Init<u32>(0x5a28, 0);
    InitVec3Checked((self->Data() + 0x5a34));
    InitVec3Checked((self->Data() + 0x5a40));

    Allocator* a = g_pMemAlloc_14D40B538;
    SetInvalidIndex(self, 0x5a50);
    self->Store<u64>(0x5b18, 0);
    self->Store<u64>(0x5b38, 0);
    SetInvalidPair(self, 0x5b50);
    self->Init<u32>(0x5b5c, 0);
    SetInvalidPair(self, 0x5b94);
    self->Store<u64>(0x5ba8, 0);
    self->Store<u64>(0x5bb0, 0);
    self->Store<u64>(0x5bb8, 0);
    self->Init<u32>(0x5bc0, 0);
    self->Init<u32>(0x5bc8, 0xbf800000u);
    self->Init<u8>(0x5bcc, 0);
    self->Init<u32>(0x5bd0, 0);
    self->Init<u32>(0x5bd8, 0xbf800000u);
    self->Init<u8>(0x5bdc, 0);
    self->Store<u64>(0x5be0, 0);
    self->Init<u32>(0x5be8, 0xbf800000u);
    self->Init<u32>(0x5bf0, 0xbf800000u);

    self->Init<void*>(0x5c08, nullptr);
    self->Init<s64>(0x5c10, 4);
    self->Init<s64>(0x5c18, 0);
    if (!a)
    {
        a = GetAllocator_140462930();
        g_pMemAlloc_14D40B538 = a;
    }
    self->Init<void*>(0x5c08, reinterpret_cast<void* (*)(Allocator*, size_t)>(a->vtable[1])(a, 0x50));
    self->Init<u32>(0x5c20, 0);

    SetInvalidIndex(self, 0x5c50);
    self->Init<u32>(0x5c68, 0xbf800000u);
    SetInvalidPair(self, 0x5cdc);
    SetInvalidIndex(self, 0x5ce4);
    self->Init<u32>(0x5d30, 1);
    self->Store<u64>(0x5d34, 1);
    self->Store<u64>(0x5d40, 0);
    self->Init<u32>(0x5d3c, 0);
    self->Init<u32>(0x5d2c, 1);
    self->Init<s32>(0x5d28, -1);
    self->Init<u8>(0x5d4c, 0);
    self->Store<u64>(0x5d68, 0);
    SetInvalidIndex(self, 0x5d7c);
    self->Store<u64>(0x5db0, 0);
    struct S5E20 { const byte* vt; u64 a, b; u16 c; S5E20() : vt(VTable_14159AE88), a(0), b(0), c(0) {} };
    new (self->Data() + 0x5e20) S5E20();
    SetInvalidIndex(self, 0x5e90);
    SetInvalidPair(self, 0x5f04);

    InitTimer(self, 0x5fe0, VTable_1414DA970);
    InitTimer(self, 0x6008, VTable_141596E78);
    InitTimer(self, 0x6030, VTable_1414DA970);
    InitTimer(self, 0x6058, VTable_1414DA970);
    InitTimer(self, 0x6080, VTable_1414DA970);
    InitTimer(self, 0x60a8, VTable_1414DA970);
    InitTimer(self, 0x60d0, VTable_1414DA970);
    InitTimer(self, 0x60f8, VTable_1414DA970);
    InitTimer(self, 0x6120, VTable_141596E78);
    InitTimer(self, 0x6148, VTable_1414DA970);
    InitTimer(self, 0x6170, VTable_1414DA970);
    InitTimer(self, 0x6198, VTable_1414DA970);
    InitTimer(self, 0x61c0, VTable_1414DA970);
    InitTimer(self, 0x61e8, VTable_1414DA970);
    InitTimer(self, 0x6210, VTable_1414DA970);
    InitTimer(self, 0x6238, VTable_1414DA970);
    InitTimer(self, 0x6260, VTable_1414DA970);
    InitTimer(self, 0x6288, VTable_1414DA970);
    InitTimer(self, 0x62b0, VTable_1414DA970);
    InitTimer(self, 0x62d8, VTable_1414DA970);
    InitTimer(self, 0x6300, VTable_1414DA970);
    InitTimer(self, 0x6328, VTable_1414DA970);
    InitTimer(self, 0x6350, VTable_1414DA970);
    InitTimer(self, 0x6378, VTable_1414DA970);
    InitTimer(self, 0x63a0, VTable_1414DA970);

    self->Store<u64>(0x63c8, 0);
    self->Store<u64>(0x63d0, 0);
    self->Store<u64>(0x63d8, 0);
    self->Init<u32>(0x63e0, 0);

    self->Init<const byte*>(0x64b8, VTable_1414EFA10);
    self->Init<const byte*>(0x64d0, VTable_1414EFA10);
    self->Init<const byte*>(0x64e8, VTable_1414EFA10);

    self->Init<const byte*>(0x6500, VTable_1414EB460);
    self->Init<const byte*>(0x6510, VTable_1414EB460);
    self->Init<const byte*>(0x6520, VTable_1414EB460);
    self->Store<u64>(0x64c4, 0);
    self->Init<const byte*>(0x6530, VTable_1414EB460);
    self->Init<u32>(0x64cc, 0);
    self->Init<const byte*>(0x6540, VTable_1414EB460);
    self->Store<u64>(0x64dc, 0);
    self->Init<const byte*>(0x6550, VTable_1414EB460);
    self->Init<u32>(0x64e4, 0);
    self->Store<u64>(0x64f4, 0);
    self->Init<u32>(0x64fc, 0);

    SetInvalidIndex(self, 0x65e0);
    self->Init<const byte*>(0x6608, VTable_141595AA8);
    self->Init<const byte*>(0x6610, VTable_1413AA328);

    CriticalSection* cs = new (self->Data() + 0x6620) CriticalSection;
    InitializeCriticalSectionAndSpinCount(cs, 4000);
    EnterCriticalSection(cs);
    self->Init<u32>(0x6618, 0);
    _WriteBarrier();
    LeaveCriticalSection(cs);

    self->SetNetVar<u32>(0x64b0, 4);
    self->Init<NPC*>(0x5d68, self);
    self->Init<u32>(0xd04, 0);

    if (self->Load<s32>(0x48c) != -1)
    {
        reinterpret_cast<void (*)(NPC*, void*)>(self->Load<void**>(0)[0x7b8 / 8])(self, (self->Data() + 0x48c));
        self->Init<s32>(0x48c, -1);
    }
    byte* p488 = self->Data() + 0x488;
    if (self->Load<s32>(0x488) != -1)
    {
        NPC* outer = reinterpret_cast<NPC*>(p488 - 0x488);
        reinterpret_cast<void (*)(NPC*, void*)>(outer->Load<void**>(0)[0x7a0 / 8])(outer, p488);
        self->Init<s32>(0x488, -1);
    }

    self->Init<u32>(0x649c, 1);
    self->Init<s32>(0x6430, -1);
    self->Store<u64>(0x5a6c, 0);
    self->Store<u64>(0x5a74, 1);

    self->SetNetVar<u32>(0x5b40, 0);
    self->SetNetVar<u32>(0x5b44, 0);

    self->Store<u64>(0x5cd0, 0);
    self->Store<u64>(0x5c48, 0);
    self->Store<u64>(0x5c40, 0);
    self->Store<u64>(0x5c28, 0);
    self->Store<u64>(0x5b48, 0);
    self->Store<u64>(0x5c38, 0);
    self->Store<u64>(0x5c30, 0);
    self->Store<u64>(0x5978, 0);
    self->Store<u64>(0x5980, 0);
    self->Init<u32>(0x5988, 0);
    self->Init<u8>(0x5e42, 0);
    self->Store<u64>(0x5e44, 0);
    self->Store<u64>(0x5e4c, 0);
    self->Init<u32>(0x5e54, 0);
    self->Store<u64>(0x5c80, 0);
    self->Store<u64>(0x5c88, 0);
    self->Store<u64>(0x5c90, 0);
    self->Store<u64>(0x5c6c, 0);
    self->Store<u64>(0x5c74, 0);
    self->Init<u32>(0x5e94, 0);
    self->Init<u32>(0x5bf8, 0);
    self->Init<u8>(0x5c00, 0);
    self->Init<u32>(0x15f4, 0);
    self->Init<u32>(0x65c4, 0x202400b);
    self->Store<u64>(0x5de0, 0);
    self->Init<u32>(0x5cf0, 0);
    self->Store<u64>(0x5cfc, 0);
    self->Init<u32>(0x5d08, 0);
    self->Store<u64>(0x5d10, 0);
    self->Init<u32>(0x6480, 0);
    self->Store<u64>(0x5c98, 0);

    const char* cvarStr;
    if (g_ConVar_1427BE970.flags & 0x1000)
    {
        cvarStr = "FCVAR_NEVER_AS_STRING";
    }
    else
    {
        const char* s = g_ConVar_1427BE970.parent->strVal;
        cvarStr = s ? s : "";
        _ReadBarrier();
    }
    self->Init<const char*>(0x5ee0, PoolString(cvarStr));
    self->Store<u64>(0x5ed8, 0);
    self->Store<u64>(0x5ef4, 0);
    self->Store<u64>(0x5efc, 0);
    self->Init<u8>(0x5d20, 0);
    self->Init<u32>(0x5c7c, 0x3f733333u);
    self->Store<u64>(0x5d70, 0);
    self->Init<u32>(0x5d78, 0);
    SetInvalidIndex(self, 0x5d7c);
    self->Init<u32>(0x5db8, 0);
    self->Init<u32>(0x5dc8, 0);
    {
        float nan = QuietNaN();
        self->Init<float>(0x5dc4, nan);
        self->Init<float>(0x5dc0, nan);
        self->Init<float>(0x5dbc, nan);
    }
    self->Store<u64>(0x5ec8, 0);
    self->Store<u64>(0x5ed0, 0);
    self->Init<u32>(0x5e14, 0x7f7fffff);
    self->Init<u32>(0x5eb4, 0xbf800000u);
    self->Init<u32>(0x5eb8, 0xbf800000u);
    self->Init<u32>(0x5ec0, 0);
    self->Init<u32>(0x6400, 0);
    self->Init<u8>(0x5e01, 0);
    self->Init<u16>(0x63fc, 0);
    self->Init<u32>(0x6464, 0x3f800000u);
    self->Init<u32>(0x6468, 0x3f800000u);
    self->Store<u64>(0x5e88, 0);
    self->Store<u64>(0x5dd0, 0);
    self->Init<u32>(0x5c04, 0);
    self->Init<u8>(0x63f0, 1);
    self->Init<u8>(0x63f1, 0);
    self->Init<u8>(0x63f3, 1);
    self->Init<u8>(0x63f4, 1);
    self->Init<u8>(0x63f5, 0);
    self->Init<u8>(0x63f6, 0);
    self->Store<u64>(0x65d4, 0);
    self->Init<u32>(0x65dc, 0);
    SetInvalidIndex(self, 0x65e0);
    self->Init<float>(0x65e4, g_vecInvalid_141F06DE0.x);
    self->Init<float>(0x65e8, g_vecInvalid_141F06DE0.y);
    self->Init<float>(0x65ec, g_vecInvalid_141F06DE0.z);
    self->Store<u64>(0x65f0, 0);
    self->Init<u32>(0x65f8, 0);
    self->Init<u32>(0x63f8, 0);
    self->Store<u16>(0x5dff, 0);
    self->Init<u8>(0x5bf4, 0);
    self->Init<u8>(0x5a4e, 1);
    self->Init<u32>(0x5dec, 0);
    SetInvalidPair(self, 0x5df0);
    self->Init<u32>(0x5df8, 0);
    self->Init<u32>(0x5bfc, 0);
    self->Store<u64>(0x5f14, 0x64);
    self->Init<u32>(0x5f0c, 0);
    self->Init<u32>(0x5f1c, 0);
    self->Init<s16>(0x5a94, -1);
    self->Init<u8>(0x5a97, 0);
    self->Init<u32>(0x5b64, 0);
    self->Init<u8>(0x59ec, 0);
    self->Init<u32>(0x59e8, 0x3f800000u);

    SubStateChanged(self, 0xe58);
    self->Store<u64>(0xe58, 0);
    {
        byte* f2 = (self->Data() + 0xe4c);
        byte* s2p = f2 - (0xe4c - 0xe38);
        _ReadBarrier();
        void** vt2;
        memcpy(&vt2, s2p, sizeof(vt2));
        self->Store<u64>(0xe60, 0);
        reinterpret_cast<void (*)(void*, void*)>(vt2[0])(s2p, f2);
    }
    self->Store<u64>(0xe4c, 0);
    {
        byte* f3 = (self->Data() + 0xe90);
        byte* s3p = f3 - (0xe90 - 0xe38);
        _ReadBarrier();
        void** vt3;
        memcpy(&vt3, s3p, sizeof(vt3));
        self->Init<u32>(0xe54, 0);
        reinterpret_cast<void (*)(void*, void*)>(vt3[0])(s3p, f3);
    }
    self->Store<u64>(0xe90, 0);
    self->Store<u64>(0xe98, 0);

    self->Store<u64>(0x6440, 0);
    self->Store<u64>(0x6438, 0);
    self->Store<u64>(0x6448, 0);
    self->Store<u64>(0x6450, 0);
    _ReadBarrier();
    self->Store<u64>(0x6458, 0);

    void* selfPtr = self;
    EnterCriticalSection(&g_AIListLock_165789460);
    VecAddToTail_1401E97E0(&g_AIList_1657894A8, &selfPtr);
    LeaveCriticalSection(&g_AIListLock_165789460);

    s32 aiCount = g_AIList_1657894A8.count;
    if (aiCount == 1)
    {
        g_flAIBudgetTime_14D4ECF98 = -1.0f;
        g_nAIBudget0_14D4ECF84 = 0;
        g_nAIBudget1_14D4ECFC4 = 0;
    }
    else if (aiCount > 190)
    {
        if (g_pAIScriptFn_141729428)
            ScriptCall_141055BF0(g_pScriptVM_14D4EA680, g_pAIScriptFn_141729428, nullptr, 0, nullptr, nullptr);
        Error_1408DDB70("Exceeded AI entity budget (%d). Check log for list of AI entities", 190);
    }

    self->Init<s32>(0x59d0, -1);
    self->Init<u32>(0x59d4, 0);
    self->SetNetVar<u32>(0x3a4, 9);

    self->Store<u64>(0x5f20, 10);
    self->Init<u32>(0x5f28, 0);
    self->Store<u64>(0x5f30, 0);
    self->Store<u64>(0x5f38, 0);
    self->Init<u32>(0x5f40, 0xbf800000u);
    self->Init<u16>(0x5f44, 0);
    self->Store<u64>(0x5f48, 0);
    self->Init<u32>(0x5f50, 0);
    self->Store<u64>(0x5f58, 0);
    self->Init<u32>(0x5f60, 0);
    self->Store<u64>(0x5f68, 0);
    self->Init<u32>(0x5f70, 0);
    self->Store<u64>(0x5f78, 0);
    self->Init<u32>(0x5f80, 0);
    self->Store<u64>(0x5f88, 0);
    self->Init<u32>(0x5f90, 0);
    self->Store<u64>(0x5f98, 0);
    self->Init<u32>(0x5fa0, 0);
    self->Init<u32>(0x5fa8, 0);
    self->Store<u64>(0x5fb4, 0);
    self->Init<u32>(0x5fbc, 0);
    self->Init<u8>(0x5fc0, 0);
    {
        float nan = QuietNaN();
        self->Init<float>(0x5fcc, nan);
        self->Init<float>(0x5fc8, nan);
        self->Init<float>(0x5fc4, nan);
    }
    self->Init<u32>(0x5fd0, 0);
    self->Init<u32>(0x5fd8, 0);
    self->Init<u32>(0x59f4, 4);
    self->Init<s32>(0x59f0, -1);
    self->Init<s32>(0x5b20, -1);
    self->Init<s32>(0x5b24, -1);
    self->Init<s32>(0x5b28, -1);
    SetInvalidPair(self, 0x5ac4);
    self->Init<u32>(0x5cbc, 0);
    self->Store<u64>(0x5eac, 0x45000000);
    self->Init<u32>(0x5ea0, 0);
    self->Store<u64>(0x5ea4, 0x45000000);
    self->Store<u64>(0x63e8, 0);
    self->Init<u8>(0x5975, 0);
    self->Init<u8>(0x5976, 1);
    self->Init<u8>(0x5977, 0);
    self->Init<u8>(0x5974, 0);
    self->Init<u8>(0x63b, 1);
    self->Init<Quat>(0x6584, g_quatIdentity_141F06DA0);
    ExpandRotation_14042E410((self->Data() + 0x6584), (self->Data() + 0x6594));
    self->Init<float>(0x5a80, g_flDefaultInterval_14172BC60);

    self->SetNetVar<u32>(0xd8, self->Load<u32>(0xd8) | 0x8000u);
    self->Store<u64>(0x5cc8, 0);
    self->Init<u32>(0x5cc0, 0x1000001);
    if (self->Load<u32>(0xe8) != 3)
    {
        self->Init<u32>(0xe8, 3);
        Refresh_140D649B0(self);
    }

    u32 f230 = self->Load<u32>(0x230);
    f230 |= 0x08000000u;
    _ReadBarrier();
    f230 &= ~0x00200000u;
    if (g_bFragDroneDefault_14D4EBF4D)
    {
        self->Init<u32>(0x230, f230);
        struct StrT { const char* p; };
        StrT cls = { PoolString("npc_frag_drone") };
        self->Init<StrT>(0x78, cls);
        if (self->Load<const char*>(0x5c8) != cls.p)
        {
            self->NetworkStateChanged();
            self->Init<StrT>(0x5c8, cls);
        }
        self->NetworkStateChanged();
        { char* p = reinterpret_cast<char*>(self->Data() + 0x6560); strncpy_1411BD6D0(p, "#NPC_SPECTRE_SUICIDE", 0x20); p[0x1f] = 0; }
        self->SetNetVar<u32>(0xb2c, 1);
        InitState_140B72690((self->Data() + 0x328), 11);
        SetCollisionFlags_140B72A90((self->Data() + 0x328), 16);
        SetEnemy_140EA3E40(self, nullptr, false);
        SetEntityTeam_140CFC820(self, 100);
        self->SetNetVar<u8>(0xdc0, 1);
        self->SetNetFloat(self->interval, -1.0f);
        if (self->Load<s32>(0x488) != 30)
        {
            NPC* outer = reinterpret_cast<NPC*>(p488 - 0x488);
            reinterpret_cast<void (*)(NPC*, void*)>(outer->Load<void**>(0)[0x7a0 / 8])(outer, p488);
            self->Init<s32>(0x488, 30);
        }
        self->SetNetVar<u8>(0x4a4, 2);
        u32 f234 = self->flags234;
        u32 new234 = f234 | 0x800u;
        if (f234 != new234)
        {
            reinterpret_cast<void (*)(NPC*, void*)>(self->Load<void**>(0)[0x6f8 / 8])(self, (self->Data() + 0x234));
            self->flags234 = new234;
        }
        if (self->scaleX != 1.0f)
        {
            SubStateChanged(self, 0xea0);
            self->scaleX = 1.0f;
        }
        if (self->scaleY != 1.2f)
        {
            SubStateChanged(self, 0xea4);
            self->scaleY = 1.2f;
        }
        self->SetNetFloat(self->scale, 1.0f);
        self->SetNetVar<u32>(0xdbc, 0x41c);
        self->SetNetVar<u32>(0xd8, 0x9001);
        SetMovement_140CFA4A0(reinterpret_cast<u8*>(self), 3, 0);
        Vec3 mins(-16.0f, -16.0f, 0.0f);
        Vec3 maxs(16.0f, 16.0f, 72.0f);
        UpdateCollision_140B73330((self->Data() + 0x328), &mins, &maxs);
    }
    else
    {
        self->Init<u32>(0x230, f230);
    }

    return self;
}
