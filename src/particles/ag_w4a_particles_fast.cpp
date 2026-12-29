// Source Engine particles, entity handle, Squirrel VM, and player helpers (default /fp:fast).

#include "tier0/platform.h"
#include <cstring>

extern "C" short _InterlockedOr16(short volatile* Destination, short Value);
#pragma intrinsic(_InterlockedOr16)
extern "C" short _InterlockedAnd16(short volatile* Destination, short Value);
#pragma intrinsic(_InterlockedAnd16)

struct EntityEntry
{
    u8* ent;
    u32 serial;
    u32 pad_0c;
    u8  pad_10[0x20];
};
static_assert(sizeof(EntityEntry) == 0x30, "EntityEntry size");

struct EHandle
{
    u32 index;
    u8* Get() const;
};

struct DirtyFlagTable
{
    u8  pad_00[0x40];
    s16 flags[1];
};

struct GlobalsBase
{
    u8              pad_00[0x10];
    s32             tickCount; // +0x10
    u8              pad_14[0x28];
    s32             gameMode;  // +0x3c
    u8              pad_40[0x38];
    DirtyFlagTable* dirty;     // +0x78
};

struct RefObj
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct SQVal
{
    u32 type;
    u32 pad_04;
    union
    {
        RefObj*     ref;
        const char* strObj;
        u64         u64Val;
        s32         intVal;
    };

    FORCEINLINE const char* Text() const
    {
        return reinterpret_cast<const char*>(ref) + 0x40;
    }
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQShared
{
    u8    pad_00[0x4250];
    void* activeVM;    // +0x4250
    void* keyCtx;      // +0x4258
    u8    pad_4260[0x128];
    void  (__fastcall* printFn)(void* vm, const char* fmt, const char* text); // +0x4388
};

struct SQVM
{
    u8        pad_00[0x08];
    SQVM*     rootVM;       // +0x08
    u8        pad_10[0x44];
    s32       stackBaseIdx; // +0x54
    SQVal*    stackBase;    // +0x58
    SQShared* shared;       // +0x60
    u8        pad_68[0x10];
    u32       top;          // +0x78
    u8        pad_7c[0x0c];
    SQVal*    stack;        // +0x88
};

struct SQArray
{
    u8     pad_00[0x48];
    SQVal* data; // +0x48
    s32    size; // +0x50
    FORCEINLINE SQVal& operator[](u32 i) { return data[i]; }
};

struct SQTable
{
    u8 pad_00[0x00];
};

struct DataTable
{
    s32          count; // +0x00
    u32          pad_04;
    const char** names; // +0x08 (stride 0x10)
};

struct DataTableEntry
{
    const char* name; // +0x00
    u64         pad;  // +0x08
};
static_assert(sizeof(DataTableEntry) == 0x10, "DataTableEntry size");

struct DataTableHashEntry
{
    u64        key;   // +0x00
    u64        pad08; // +0x08
    DataTable* table; // +0x10
    u64        pad18; // +0x18
};
static_assert(sizeof(DataTableHashEntry) == 0x20, "DataTableHashEntry size");

struct DataTableHash
{
    u8                 pad_00[0x1000];
    DataTableHashEntry entries[0x40000];
};

struct StudioHdrWrap
{
    u8    pad_00[0x08];
    void* hdr;   // +0x08
    void* extra; // +0x10
};

struct EntEffects
{
    u8  pad_00[0x58];
    s16 edict;   // +0x58
    u8  pad_5a[0x6e];
    u32 effects; // +0xc8
};

extern "C" EntityEntry    g_EntityList_14241f1a8[];
extern "C" GlobalsBase*   g_pGlobals_14d4ec368;
extern "C" void*          g_pConVar_14d4ec388;
extern "C" SQVM*          g_pServerVM_14d4ea680;
extern "C" SQVM*          g_pClientVM_14d4d9700;
extern "C" u32            g_MainThreadId_1641e443c;
extern "C" s32            g_VMThreadSlot_14d4ee8b8[];
extern "C" u64            g_CachedDTKey_1694fe658;
extern "C" DataTable*     g_CachedDTVal_1694fe668;
extern "C" DataTableHash  g_DTHash_16723fb30;
extern "C" u32 (__stdcall *__imp_GetCurrentThreadId_141296978)(void);

extern "C" void Error_1408ddb70(const char* fmt, ...);
extern "C" bool CheckWeapon_140b51f80(u8* wepArray, u8* ent);
extern "C" u8*  Player_GetActiveWeapon_140b54880(u8* player);
extern "C" StudioHdrWrap* Entity_LockStudioHdr_140b38a40(u8* self);
extern "C" s32  Studio_GetActivity_140b41c30(StudioHdrWrap* hdr, s32 seq, s32 flag);
extern "C" u8*  Studio_GetSeqDesc_1401d1f80(StudioHdrWrap* hdr, s32 seq);
extern "C" void Entity_FlagChanged_140d649b0(u8* self);
extern "C" const char* Entity_GetDebugName_140b61e30(u8* self);
extern "C" void SQ_ToString_141063980(SQVM* vm, s32 idx);
extern "C" void SQVM_PrintObjVal_14109aed0(SQVM* vm, SQVal* src, SQVal* dst);
extern "C" void SQVM_RaiseError_1410833a0(SQVM* vm, const char* fmt, ...);
extern "C" s32  SQ_ThrowError_1410651e0(SQVM* vm, const char* msg);
extern "C" void SQ_PushItem_140b1d320(SQVM* vm, SQVal* val);
extern "C" void SQ_ArrayShrink_140b1d8c0(SQArray* arr);
extern "C" void SQ_SetKey_140b294a0(void* ctx, const char* k, const char* v);
extern "C" bool SQ_TableGet_140b373c0(void* tbl, SQVal* key, SQVal* out);
extern "C" void SQ_TableRemove_140b36b60(void* tbl, SQVal* key);
extern "C" void Script_SetNetVar_140c18a70(u8* self, const char* name, s32 a, s32 b, void* val);
extern "C" void StdString_Assign_1401e1300(void* dst, const char* src, u64 len);
extern "C" void* SQ_Realloc_14108d990(void* ptr, u32 oldBytes, u32 newBytes, u32 type);
extern "C" u8*  SQ_TrackObj_140b34650(void* tbl, SQVal* val, void* out1, void* out2, u8 flag);
extern "C" void SQ_PostCall_1410617d0(SQVM* vm);
extern "C" s32  V_stricmp_140466d30(const char* a, const char* b);
extern "C" SQVal g_GlobalSQVal_142348b20;

inline u8* EHandle::Get() const
{
    if (index != 0xFFFFFFFFu)
    {
        EntityEntry* entry = &g_EntityList_14241f1a8[index & 0xFFFFu];
        if (entry->serial == (index >> 16))
            return entry->ent;
    }
    return nullptr;
}

static FORCEINLINE void MarkNetworkDirty(s16 dirtyIdx)
{
    if (dirtyIdx != -1)
    {
        DirtyFlagTable* tbl = g_pGlobals_14d4ec368->dirty;
        _InterlockedOr16(&tbl->flags[dirtyIdx], 0x200);
    }
}

static FORCEINLINE void ReleaseSQVal(SQVal* v)
{
    if ((v->type & 0x8000000u) && (v->ref->refs += -1) == 0)
        v->ref->Release();
}

static FORCEINLINE void WrongArgType(SQVM* vm, SQVal* arg, const char* expected)
{
    SQVal tmp;
    tmp.type = 0x1000001u;
    tmp.pad_04 = 0;
    tmp.ref = nullptr;
    SQVM_PrintObjVal_14109aed0(vm, arg, &tmp);
    SQVM_RaiseError_1410833a0(vm, "wrong argument type, expected '%s' got '%.50s'", expected, tmp.Text());
    if ((tmp.type & 0x8000000u) != 0 && --tmp.ref->refs == 0)
        tmp.ref->Release();
}

static FORCEINLINE bool GetStringArg(SQVM* vm, s32 idx, const char** out)
{
    SQVal* arg = &vm->stackBase[idx];
    if (arg->type != 0x8000010u)
    {
        WrongArgType(vm, arg, "string");
        return false;
    }
    *out = arg->Text();
    return true;
}

static FORCEINLINE void AssignSQVal(SQVal* dst, const SQVal& src)
{
    if (src.type & 0x8000000u)
        ++src.ref->refs;
    if (dst->type & 0x8000000u)
    {
        RefObj* old = dst->ref;
        *dst = src;
        old->refs += -1;
        if (old->refs == 0)
            old->Release();
    }
    else
    {
        *dst = src;
    }
}

static FORCEINLINE void PushSQObj(SQVM* vm, const SQVal& val)
{
    if (val.type & 0x8000000u)
        ++val.ref->refs;
    SQVal* dst = &vm->stack[vm->top++];
    AssignSQVal(dst, val);
    if ((val.type & 0x8000000u) != 0 && --val.ref->refs == 0)
        val.ref->Release();
}

static FORCEINLINE SQVM* GetActiveThreadVM()
{
    u32 tid = __imp_GetCurrentThreadId_141296978();
    u32 isClient = (tid != g_MainThreadId_1641e443c) ? 1u : 0u;
    s32 slot = g_VMThreadSlot_14d4ee8b8[isClient];
    if (slot)
    {
        SQVM** base = reinterpret_cast<SQVM**>(g_VMThreadSlot_14d4ee8b8);
        SQVM* vm = base[(static_cast<u64>(isClient) << 9) + slot];
        if (vm)
            return static_cast<SQVM*>(vm->rootVM->shared->activeVM);
    }
    SQVM* fallback = g_pServerVM_14d4ea680;
    if (!isClient)
        fallback = g_pClientVM_14d4d9700;
    return static_cast<SQVM*>(fallback->rootVM->shared->activeVM);
}

static FORCEINLINE void* GetWeaponOrViewEntity(u8* self)
{
    u8* ent = reinterpret_cast<EHandle*>(self + 0x16cc)->Get();
    if (ent)
        return ent;
    return Player_GetActiveWeapon_140b54880(self);
}

static FORCEINLINE bool HasWeaponFlag(u8* wep)
{
    s32 idx = *reinterpret_cast<s32*>(wep + 0x1324);
    if (idx >= 0)
    {
        u8* data = *reinterpret_cast<u8**>(wep + 0x15a8);
        if (data[(static_cast<s64>(idx) << 8) + 0x578a4])
            return true;
    }
    return *reinterpret_cast<u16*>(wep + 0x2776) != 0;
}

// Return whether three-weapon mode is enabled for the current game mode.
// @decomp va=0x140bf2720 symbol=Player_ThreeWeaponsEnabled_140BF2720 status=cleaned name=sub_140bf2720 subsys=particles
extern "C" DECOMP_NOINLINE bool Player_ThreeWeaponsEnabled_140BF2720()
{
    if (g_pGlobals_14d4ec368->gameMode == 3)
        return false;
    void* cv = g_pConVar_14d4ec388;
    using GetKeyFn = const char* (*)(void*, const char*);
    const char* val = (*reinterpret_cast<GetKeyFn**>(cv))[0x2e0 / 8](cv, "enable_three_weapons");
    if (val && val[0] != '1')
        return false;
    return true;
}

// Return weapon entity at +0x16dc if validated by CheckWeapon_140b51f80.
// @decomp va=0x140b52e60 symbol=Entity_GetValidatedWeapon_140B52E60 status=cleaned name=sub_140b52e60 subsys=particles
extern "C" DECOMP_NOINLINE u8* Entity_GetValidatedWeapon_140B52E60(u8* self)
{
    u8* ent = reinterpret_cast<EHandle*>(self + 0x16dc)->Get();
    if (!CheckWeapon_140b51f80(self + 0x1688, ent))
        return nullptr;
    return ent;
}

// Return indexed weapon entity at +0x16dc if validated by CheckWeapon_140b51f80.
// @decomp va=0x140bf2550 symbol=Player_GetValidatedWeaponAt_140BF2550 status=cleaned name=sub_140bf2550 subsys=particles
extern "C" DECOMP_NOINLINE u8* Player_GetValidatedWeaponAt_140BF2550(u8* self, s32 idx)
{
    u8* ent = reinterpret_cast<EHandle*>(self + 0x16dc)[idx].Get();
    if (!CheckWeapon_140b51f80(self + 0x1688, ent))
        return nullptr;
    return ent;
}

// Print script argument 2 via VM print callback.
// @decomp va=0x140b1e400 symbol=SQ_PrintArg_140B1E400 status=cleaned name=sub_140b1e400 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_PrintArg_140B1E400(SQVM* vm)
{
    SQ_ToString_141063980(vm, 2);
    SQVal* topVal = &vm->stack[vm->top - 1];
    const char* text;
    if (topVal->type != 0x8000010u)
    {
        WrongArgType(vm, topVal, "string");
    }
    else
    {
        text = topVal->Text();
    }
    auto printFn = vm->shared->printFn;
    if (printFn)
        printFn(vm, "%s", text);
    return 0;
}

// Set a string key-value pair on VM context object (+0x4258).
// @decomp va=0x140b245c0 symbol=SQ_SetContextKeyValue_140B245C0 status=cleaned name=sub_140b245c0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_SetContextKeyValue_140B245C0(SQVM* vm)
{
    void* ctx = vm->shared->keyCtx;
    const char* key = "";
    const char* val = "";
    GetStringArg(vm, 1, &key);
    GetStringArg(vm, 2, &val);
    SQ_SetKey_140b294a0(ctx, key, val);
    return 0;
}

struct StdStrBuf
{
    union
    {
        char  buf[16];
        char* ptr;
    };
    u64 size; // +0x10
    u64 cap;  // +0x18

    FORCEINLINE const char* CStr() const
    {
        return (cap < 16) ? buf : ptr;
    }

    FORCEINLINE void InitEmpty()
    {
        size = 0;
        cap = 15;
        buf[0] = '\0';
    }

    FORCEINLINE void CopyFrom(const StdStrBuf& other)
    {
        if (this != &other)
            StdString_Assign_1401e1300(this, other.CStr(), other.size);
    }
};
static_assert(sizeof(StdStrBuf) == 0x20, "StdStrBuf size");

struct StrEntryA
{
    s32       id;      // +0x00
    u32       pad04;   // +0x04
    StdStrBuf str;     // +0x08
    s32       f28;     // +0x28
    u32       pad2c;   // +0x2c
    u8        b30[16]; // +0x30
    s32       f40;     // +0x40
    u32       pad44;   // +0x44
    u8        b48[16]; // +0x48
};

struct StrEntryB
{
    s32       a;  // +0x00
    s32       b;  // +0x04
    StdStrBuf s1; // +0x08
    StdStrBuf s2; // +0x28
};

extern "C" void SQ_ArrayResize_140b241f0(void* arrVec, s32 newSize, const SQVal* fillVal);

static FORCEINLINE bool SQValsEqual(const SQVal& a, const SQVal& b)
{
    return a.ref == b.ref && a.type == b.type && a.pad_04 == b.pad_04;
}

// Copy-construct StrEntryA containing a std::string and fixed payload.
// @decomp va=0x140b243c0 symbol=StrEntryA_CopyCtor_140B243C0 status=cleaned name=sub_140b243c0 subsys=particles
extern "C" DECOMP_NOINLINE StrEntryA* StrEntryA_CopyCtor_140B243C0(StrEntryA* dst, const StrEntryA* src)
{
    dst->str.InitEmpty();
    dst->id = src->id;
    dst->str.CopyFrom(src->str);
    dst->f28 = src->f28;
    std::memcpy(dst->b48, src->b48, 16);
    std::memcpy(dst->b30, src->b30, 16);
    dst->f40 = src->f40;
    return dst;
}

// Copy-construct StrEntryB containing two std::string fields.
// @decomp va=0x140b24320 symbol=StrEntryB_CopyCtor_140B24320 status=cleaned name=sub_140b24320 subsys=particles
extern "C" DECOMP_NOINLINE StrEntryB* StrEntryB_CopyCtor_140B24320(StrEntryB* dst, const StrEntryB* src)
{
    dst->s1.InitEmpty();
    dst->s2.InitEmpty();
    dst->a = src->a;
    dst->b = src->b;
    dst->s1.CopyFrom(src->s1);
    dst->s2.CopyFrom(src->s2);
    return dst;
}

// Remove the first matching element from a Squirrel array by swapping with the end.
// @decomp va=0x140b20200 symbol=SQ_ArrayRemoveValue_140B20200 status=cleaned name=sub_140b20200 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_ArrayRemoveValue_140B20200(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    SQArray* arr = reinterpret_cast<SQArray*>(base[0].ref);
    s32 size = arr->size;
    for (s32 i = 0; i < size; )
    {
        if (SQValsEqual((*arr)[i], base[1]))
        {
            --size;
            AssignSQVal(&(*arr)[i], (*arr)[size]);
        }
        else
        {
            ++i;
        }
    }
    SQVal nullVal;
    nullVal.type = 0x1000001u;
    nullVal.pad_04 = 0;
    nullVal.u64Val = 0;
    SQ_ArrayResize_140b241f0(reinterpret_cast<u8*>(arr) + 0x40, size, &nullVal);
    return 0;
}

