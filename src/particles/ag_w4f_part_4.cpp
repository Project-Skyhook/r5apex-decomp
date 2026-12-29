// Source Engine entity, Squirrel VM, and damage-info helpers.
#include "tier0/platform.h"
#include <cstring>

extern "C" short _InterlockedOr16(short volatile* Destination, short Value);
#pragma intrinsic(_InterlockedOr16)
extern "C" short _InterlockedAnd16(short volatile* Destination, short Value);
#pragma intrinsic(_InterlockedAnd16)

namespace
{
struct DirtyFlagTable
{
    u8  pad_00[0x40];
    s16 flags[1];
};

struct GlobalsBase
{
    u8              pad_00[0x78];
    DirtyFlagTable* dirty; // +0x78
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
    void* activeVM; // +0x4250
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

struct DataTable
{
    s32          count; // +0x00
    u32          pad_04;
    u8*          names; // +0x08 (stride 0x10)
};

struct IModelInfo
{
    virtual void Slot0() = 0;
    virtual void* GetModel(s32 idx) = 0;
    virtual void Slot2() = 0;
    virtual const char* GetModelName(void* model) = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void GetModelBounds(void* model, void* mins, void* maxs) = 0;
};

struct BaseEntity
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    u8 pad_08[0x50];
    s16 edict;              // +0x58
    u8  pad_5a[0x0e];
    const char* modelName;  // +0x68
    u8  pad_70[0x08];
    const char* className;  // +0x78
    u8  pad_80[0x5e];
    s16 modelIndex;         // +0xde
    u8  pad_e0[0x158];
    const char* signifier;  // +0x238
    u8  pad_240[0x08];
    char targetName[0x10];  // +0x248
    u8  pad_258[0xd0];
    u8  collision[0x100];   // +0x328
};
static_assert(offsetof(BaseEntity, edict) == 0x58, "edict");
static_assert(offsetof(BaseEntity, modelName) == 0x68, "modelName");
static_assert(offsetof(BaseEntity, className) == 0x78, "className");
static_assert(offsetof(BaseEntity, modelIndex) == 0xde, "modelIndex");
static_assert(offsetof(BaseEntity, signifier) == 0x238, "signifier");
static_assert(offsetof(BaseEntity, targetName) == 0x248, "targetName");
static_assert(offsetof(BaseEntity, collision) == 0x328, "collision");

struct PlayerEnt
{
    u8  pad_00[0x15a8];
    u8* classInfo; // +0x15a8
    u8  pad_15b0[0x1398];
    u16 w2948;     // +0x2948
};

struct ScriptDmgObj
{
    u8  pad_00[0x08];
    u8* info; // +0x08
};
} // namespace

extern "C" {
__declspec(dllimport) u32 __stdcall GetCurrentThreadId(void);

extern GlobalsBase* g_pGlobals;         // 0x14d4ec368
extern IModelInfo*  g_pModelInfo;       // 0x14d4ec360
extern SQVM*        g_pServerVM;        // 0x14d4ea680
extern SQVM*        g_pClientVM;        // 0x14d4d9700
extern u32          g_MainThreadId;     // 0x1641e443c
extern s32          g_VMThreadSlot[];   // 0x14d4ee8b8
extern s32          g_dbgNameIdx;       // 0x16a307ef4
extern char         g_dbgNameBuf[][0x80]; // 0x16a308230
extern const char*  g_deathPkgNames[6]; // 0x14131b050
extern u8           g_dmgTypeTag[];     // 0x142348d70
extern u8           g_modelCache[];     // 0x1657893a8
extern u8           g_vecZero[16];      // 0x167215060

void __fastcall SQVM_PrintObjVal(SQVM* vm, const SQVal* src, SQVal* dst);       // 0x14109aed0
void __fastcall SQVM_RaiseError(SQVM* vm, const char* fmt, ...);                 // 0x1410833a0
void __fastcall sub_1408ddb70(const char* fmt, ...);                             // 0x1408ddb70
s32  __fastcall sub_140c18a70(void* ctx, const char* name, s32 idx, s32 a4, void* a5); // 0x140c18a70
u16  __cdecl    sub_140c73030(void);                                             // 0x140c73030
s32  __cdecl    sub_14047cbe0(char* buf, size_t sz, const char* fmt, ...);       // 0x14047cbe0
void* __fastcall sub_141056980(void* vm, void* obj, void* tag);                  // 0x141056980
s32  __cdecl    sub_140466d30(const char* a, const char* b);                     // 0x140466d30
char* __cdecl   sub_1411c1a80(char* dst, const char* src, size_t n);             // 0x1411c1a80
void __fastcall sub_140d649b0(BaseEntity* ent);                                  // 0x140d649b0
const char* __fastcall sub_14047bda0(void* cache, const char* name);             // 0x14047bda0
void __fastcall CCollisionProperty__SetCollisionBounds(void* col, const void* mins, const void* maxs); // 0x140b73330
DataTable* __fastcall sub_140b75580(SQVM* vm);                                   // 0x140b75580
bool __fastcall sub_140b373c0(void* tbl, const SQVal* key, SQVal* out);          // 0x140b373c0
void __fastcall sub_140b36b60(void* tbl, const SQVal* key);                      // 0x140b36b60
}

static FORCEINLINE SQVM* GetActiveVM()
{
    u32 side = (GetCurrentThreadId() != g_MainThreadId) ? 1 : 0;
    s32 slot = g_VMThreadSlot[side];
    SQVM* vm = nullptr;
    if (slot != 0)
        vm = *reinterpret_cast<SQVM**>(reinterpret_cast<u8*>(g_VMThreadSlot) + (static_cast<size_t>(side) * 0x200 + slot) * 8);
    if (!vm)
        vm = side ? g_pServerVM : g_pClientVM;
    return vm->rootVM->shared->activeVM ? static_cast<SQVM*>(vm->rootVM->shared->activeVM) : nullptr;
}

static FORCEINLINE void ReleaseSQVal(SQVal* v)
{
    if (v->type & 0x08000000u)
    {
        if (--v->ref->refs == 0)
            v->ref->Release();
    }
}

static FORCEINLINE const char* GetSQStringArg(SQVM* vm, const SQVal* val)
{
    if (val->type == 0x08000010u)
        return val->Text();

    SQVal tmp;
    tmp.type = 0x01000001u;
    tmp.pad_04 = 0;
    tmp.ref = nullptr;
    SQVM_PrintObjVal(vm, val, &tmp);
    SQVM_RaiseError(vm, "wrong argument type, expected '%s' got '%.50s'", "string", tmp.Text());
    ReleaseSQVal(&tmp);
    return nullptr;
}




// @decomp va=0x140b61940 symbol=Entity_SetModelIndex_ag status=cleaned name=sub_140b61940 subsys=particles
extern "C" DECOMP_NOINLINE bool Entity_SetModelIndex_ag(BaseEntity* self, s32 idx)
{
    bool changed = (self->modelIndex != idx);
    if (changed)
    {
        self->v38();
        if (self->modelIndex != static_cast<s16>(idx))
        {
            if (self->edict != -1)
                _InterlockedOr16(&g_pGlobals->dirty->flags[self->edict], 0x200);
            self->modelIndex = static_cast<s16>(idx);
        }

        if (self->edict != -1)
        {
            if (idx > 0)
                _InterlockedOr16(&g_pGlobals->dirty->flags[self->edict], 0x80);
            else
                _InterlockedAnd16(&g_pGlobals->dirty->flags[self->edict], static_cast<short>(0xff7f));
            sub_140d649b0(self);
        }

        void* model = g_pModelInfo->GetModel(idx);
        const char* mname;
        const char* p;
        if (model && (mname = g_pModelInfo->GetModelName(model)) != nullptr && mname[0] != '\0' &&
            (p = sub_14047bda0(g_modelCache, mname)) != nullptr && p[0] != '\0')
        {
            self->modelName = p;
        }
        else
        {
            self->modelName = nullptr;
        }

        if (model)
        {
            u8 mins[16], maxs[16];
            g_pModelInfo->GetModelBounds(model, mins, maxs);
            CCollisionProperty__SetCollisionBounds(self->collision, mins, maxs);
        }
        else
        {
            CCollisionProperty__SetCollisionBounds(self->collision, g_vecZero, g_vecZero);
        }

        self->v40();
        self->v48();
    }
    return changed;
}



