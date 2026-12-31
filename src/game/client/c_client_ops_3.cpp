// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "game/client/client_list_clear.h"
#include "tier0/memalloc_init.h"
#include <intrin.h>
#include <math.h>
#include <string.h>
#include <stdarg.h>

// --- Merged from c_client_ops_46.cpp ---
namespace ag_u0 {
// Client entities (< 200 B): zero-call entity, menu, and prediction helpers.

extern "C" u8 __ImageBase;

namespace AgW1cLeaf
{

struct HashSlot867
{
    u64 key;
    u64 pad08;
    u8* val;
    u64 pad18;
};

struct HandleEntry
{
    void* ptr;
    u32 serial;
    u32 pad0C;
    u8 pad10[0x10];
};

union CBaseHandle
{
    u32 raw;
    struct
    {
        u16 index;
        u16 serial;
    };
};

struct ConVar
{
    u8 pad00[0x6c];
    s32 value;
};

struct Vec3
{
    float x, y, z;
};

struct PanelNode786
{
    u8 pad00[0x18];
    PanelNode786* parent;
};

struct PanelInner786
{
    u8 pad00[0xa8];
    PanelNode786* root;
};

struct PanelData786
{
    u8 pad00[0x28];
    void* result;
};

struct PanelHolder786
{
    u8 pad00[0x48];
    PanelInner786* inner;
    PanelData786* data;
};

struct PanelArg786
{
    u32 flags;
    u32 pad04;
    PanelHolder786* holder;
};

struct InitNode716
{
    u8 pad00[0x18];
    InitNode716* next;
    u8 pad20[0x40];
    u8 initialized;
    u8 pad61[0x07];
    void (*initFn)();
};

extern "C"
{
    extern HandleEntry g_HandleTable_141F33F58[];
    extern CBaseHandle g_hPredPlayer_141732B04;
    extern ConVar* g_pPredCvar_1422E4428;
    extern u8 g_Sentinel786_142337A70;
    extern u32 g_Off867_1423880E0;

    void* Check626_1405A7500(void* ent);
}

static DECOMP_FORCEINLINE u8* ResolveGlobalHandle(const CBaseHandle& h)
{
    if (h.raw == 0xffffffffu)
        return nullptr;
    HandleEntry* e = &g_HandleTable_141F33F58[h.index];
    if (e->serial != h.serial)
        return nullptr;
    return static_cast<u8*>(e->ptr);
}

} // namespace AgW1cLeaf

using namespace AgW1cLeaf;

// @decomp va=0x1407861b0 symbol=FindMenu_1407861B0 status=cleaned name=sub_1407861b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* FindMenu_1407861B0(PanelArg786* arg)
{
    if (!arg || !(arg->flags & 0x408000u))
        return nullptr;
    PanelHolder786* holder = arg->holder;
    PanelData786* data = holder->data;
    if (!data)
        return nullptr;
    PanelNode786* node = holder->inner->root;
    PanelNode786* sent = reinterpret_cast<PanelNode786*>(&g_Sentinel786_142337A70);
    if (node == sent)
        goto found;
    if ((reinterpret_cast<u64>(node) & 0xffffffff00000000ULL) == 0xfff7fff700000000ULL)
        return nullptr;
    for (PanelNode786* p = node->parent; p; p = p->parent)
    {
        if (p == sent)
            goto found;
    }
    return nullptr;
found:
    return data->result;
}

// @decomp va=0x14071b9c0 symbol=CPrediction_SetLocalViewAngles_14071B9C0 status=cleaned name=CPrediction::SetLocalViewAngles subsys=client_entities
extern "C" DECOMP_NOINLINE void CPrediction_SetLocalViewAngles_14071B9C0(void* unused, const Vec3* angles)
{
    (void)unused;
    u8* player = ResolveGlobalHandle(g_hPredPlayer_141732B04);
    if (player && g_pPredCvar_1422E4428->value != 0)
    {
        *reinterpret_cast<float*>(player + 0x2188) = angles->x;
        *reinterpret_cast<float*>(player + 0x218c) = angles->y;
        *reinterpret_cast<float*>(player + 0x2190) = angles->z;
    }
}

static DECOMP_FORCEINLINE u8* ResolveHandleU32(u32 h)
{
    u32 i = static_cast<u16>(h);
    if (h != 0xffffffffu && g_HandleTable_141F33F58[i].serial == (h >> 16))
        return static_cast<u8*>(g_HandleTable_141F33F58[i].ptr);
    return nullptr;
}

// @decomp va=0x140854090 symbol=GetHandleFlag854_140854090 status=cleaned name=sub_140854090 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 GetHandleFlag854_140854090(const u8* self)
{
    if (ResolveHandleU32(*reinterpret_cast<const u32*>(self + 0x2860)))
        return self[0x286c];
    if (ResolveHandleU32(*reinterpret_cast<const u32*>(self + 0x2898)))
        return self[0x28a8];
    return 0;
}

static DECOMP_FORCEINLINE u8* ResolveHandleSimple(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    HandleEntry* e = &g_HandleTable_141F33F58[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return static_cast<u8*>(e->ptr);
}

// @decomp va=0x14063be20 symbol=SharedOwnerFlag750_14063BE20 status=cleaned name=shared_vfunc_63be20 subsys=client_entities
extern "C" DECOMP_NOINLINE bool SharedOwnerFlag750_14063BE20(const u8* self)
{
    u8* owner = ResolveHandleSimple(*reinterpret_cast<const u32*>(self + 0x118));
    if (owner && (owner[0x750] & 1u))
        return true;
    return (self[0x750] & 1u) != 0;
}

// @decomp va=0x140867d60 symbol=HashLookup867_140867D60 status=cleaned name=sub_140867d60 subsys=client_entities
extern "C" DECOMP_NOINLINE void** HashLookup867_140867D60(u8* self, void** out)
{
    u64 key = *reinterpret_cast<u64*>(self + 0x2130);
    u8* base = &__ImageBase;
    HashSlot867* table = reinterpret_cast<HashSlot867*>(base + 0x27240b30);
    u32 idx = static_cast<u32>(key) & 0x3ffffu;
    u8* val;
    while (true)
    {
        u64 k = table[idx].key;
        if (k == key)
        {
            val = table[idx].val;
            break;
        }
        if (k == 0)
        {
            val = nullptr;
            break;
        }
        idx = (idx + 1u) & 0x3ffffu;
    }
    s64 slotIdx = *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(val + 8) + g_Off867_1423880E0);
    *out = reinterpret_cast<void**>(base + 0x2859d630)[slotIdx];
    return out;
}

// @decomp va=0x140716330 symbol=RunInitChain716_140716330 status=cleaned name=sub_140716330 subsys=client_entities
extern "C" DECOMP_NOINLINE void RunInitChain716_140716330(InitNode716* node)
{
    do
    {
        if (!node->initialized)
        {
            node->initFn();
            node->initialized = 1;
        }
        node = node->next;
    } while (node);
}

// @decomp va=0x140626ba0 symbol=GetCheckedEnt626_140626BA0 status=cleaned name=sub_140626ba0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* GetCheckedEnt626_140626BA0(const u8* self)
{
    if (!(self[0x3ec] & 1u))
        return nullptr;
    u32 h = *reinterpret_cast<const u32*>(self + 0x1300);
    u8* ent = nullptr;
    if (h != 0xffffffffu)
    {
        u32 idx = static_cast<u16>(h);
        if (g_HandleTable_141F33F58[idx].serial == (h >> 16))
            ent = static_cast<u8*>(g_HandleTable_141F33F58[idx].ptr);
    }
    if (!ent)
        return nullptr;
    if (!Check626_1405A7500(ent))
        return nullptr;
    return ent;
}
} // namespace ag_u0

// --- Merged from c_client_ops_47.cpp ---
namespace ag_u1 {
// Client entities (< 200 B): compact entity helpers, item lookup,
// client-only slot allocator, and vector forwarder.

namespace AgW1dEntities
{

struct EntInfo
{
    u8* entity;
    u32 serial;
    u8 pad0C[0x14];
};

struct EHandle
{
    u16 index;
    u16 serial;
};

struct EntVtbl548
{
    u8 pad00[0x548];
    void (*Func548)(void* self);
};

struct Vec3
{
    float x, y, z;
};

struct ItemSysVtbl
{
    u8 pad00[0x70];
    u8* (*GetItem)(void* self, s32 idx);
};

struct ItemSys
{
    ItemSysVtbl* vtbl;
};

extern "C"
{
    extern EntInfo g_EntList_141F33F58[];
    extern EHandle g_LocalPlayer_14172E9CC;
    extern ItemSys* g_pSys771_14D4138F0;
    extern const char g_Str771_141411048[];
    extern Vec3 g_ZeroVec_167215060;
    extern u64 g_ClientEntBits_1681A0B00[128];

    void Warning_1408DDB70(const char* fmt, s32 idx);
    void Error_140464C60(const char* fmt);
    void Call7F9D20_1407F9D20(void* a, void* b, s32 c, s32 d, Vec3* v, u64 zero, s32 neg1, s32 neg2, u8 flag);
    bool ProxyBase_Init_1406E7910(void* self, void* mat, void* kv);
    float KV_GetFloat_140474A20(void* kv, const char* key, float defVal);
    const char* KV_GetString_140474AE0(void* kv, const char* key, const char* defVal);
    char* strncpy_1411BD6D0(char* dst, const char* src, size_t n);
}

struct CHoloSightOffsetProxy
{
    u8 m_pad00[0x20];
    float m_flHorizontalScalar;
    float m_flVerticalScalar;
    char m_szAttachment[260];
};

static DECOMP_FORCEINLINE u8* ResolveLocal()
{
    if (*reinterpret_cast<u32*>(&g_LocalPlayer_14172E9CC) != 0xffffffffu)
    {
        EntInfo* info = &g_EntList_141F33F58[g_LocalPlayer_14172E9CC.index];
        if (info->serial == g_LocalPlayer_14172E9CC.serial)
            return info->entity;
    }
    return nullptr;
}

} // namespace AgW1dEntities

using namespace AgW1dEntities;

// @decomp va=0x140609ba0 symbol=LocalPlayer_Call548_140609BA0 status=cleaned name=sub_140609ba0 subsys=client_entities
extern "C" DECOMP_NOINLINE void LocalPlayer_Call548_140609BA0()
{
    u8* local = ResolveLocal();
    reinterpret_cast<EntVtbl548*>(*reinterpret_cast<void**>(local))->Func548(local);
}

// @decomp va=0x140771f70 symbol=GetItemVec771_140771F70 status=cleaned name=sub_140771f70 subsys=client_entities
extern "C" DECOMP_NOINLINE Vec3 GetItemVec771_140771F70(s32 idx)
{
    if (idx >= 1)
    {
        Warning_1408DDB70(g_Str771_141411048, idx);
        return g_ZeroVec_167215060;
    }
    u8* item = g_pSys771_14D4138F0->vtbl->GetItem(g_pSys771_14D4138F0, idx);
    if (!item)
    {
        Warning_1408DDB70(g_Str771_141411048, idx);
        return g_ZeroVec_167215060;
    }
    return *reinterpret_cast<Vec3*>(item + 0xd0);
}

// @decomp va=0x1406167a0 symbol=AllocClientOnlySlot_1406167A0 status=cleaned name=sub_1406167a0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 AllocClientOnlySlot_1406167A0()
{
    for (s32 i = 0; i < 128; ++i)
    {
        u64 mask = g_ClientEntBits_1681A0B00[i];
        if (mask != ~0ULL)
        {
            u64 inv = ~mask;
            u32 bit = static_cast<u32>(__popcnt64((inv - 1) & ~inv));
            g_ClientEntBits_1681A0B00[i] = mask | (1ULL << bit);
            return -2 - (i * 64) - static_cast<s32>(bit);
        }
    }
    Error_140464C60("Too many client-only entities.\n");
    return -1;
}

// @decomp va=0x1406eadb0 symbol=CallWithZeroVec_1406EADB0 status=cleaned name=sub_1406eadb0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CallWithZeroVec_1406EADB0(void* a, void* b, s32, s32 d)
{
    Vec3 v = g_ZeroVec_167215060;
    Call7F9D20_1407F9D20(a, b, 7, d, &v, 0, -1, -1, 0);
}

// @decomp va=0x14073cf50 symbol=HoloSightOffsetProxy_Init_14073CF50 status=cleaned name=HoloSightOffsetProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool HoloSightOffsetProxy_Init_14073CF50(CHoloSightOffsetProxy* self, void* mat, void* kv)
{
    if (!ProxyBase_Init_1406E7910(self, mat, kv))
        return false;

    self->m_flHorizontalScalar = KV_GetFloat_140474A20(kv, "horizontalScalar", 0.5f);
    self->m_flVerticalScalar = KV_GetFloat_140474A20(kv, "verticalScalar", -0.5f);

    const char* attachment = KV_GetString_140474AE0(kv, "attachmentName", "");
    if (!attachment || !attachment[0])
        return false;

    char* dst = self->m_szAttachment;
    strncpy_1411BD6D0(dst, attachment, 260);
    dst[259] = '\0';
    return true;
}
} // namespace ag_u1

// --- Merged from c_client_ops_48.cpp ---
namespace ag_u2 {
// Client entity property unlinking and matching-entity query helpers.

namespace AgW3cEntities
{
struct Node722
{
    Node722* m_pNext;
    u8 m_pad08[0x02];
    u16 m_wIdx;
    u16 m_wRow;
    u16 m_wKey;
};

struct Sub722A
{
    u16 m_wBase;
    u8 m_pad02[8];
    u16 m_wStride;
    u8 m_pad0C[6];
};
static_assert(sizeof(Sub722A) == 0x12, "Sub722A");

struct Sub722B
{
    u16 m_pad00;
    u16 m_wOff;
    u32 m_pad04;
};

struct Meta722
{
    u8 m_pad00[0x30];
    Sub722A* m_pEntriesA;
    Sub722B* m_pEntriesB;
};

struct Target722
{
    Meta722* m_pMeta;
};

struct Desc722
{
    Target722* m_pTarget;
    u32 m_nOffset;
    u16 m_wIdx;
    u16 m_wRow;
};

struct ListHead722
{
    u8 m_pad00[0x10];
    Node722* m_pHead;
};

struct GlobalVars
{
    u8 m_pad00[0x34];
    s32 m_nMaxClients;
};

struct EntObjVtbl
{
    u8 m_pad00[0x30];
    void* (*GetEnt)(void* self);
};
struct EntObj { EntObjVtbl* vtbl; };

struct TargetEnt
{
    u8 m_pad00[0x58];
    u8 m_nFlags58;
    u8 m_pad59[0x9E8 - 0x59];
    u64 m_uMask9E8;
};

struct EntBaseVtbl
{
    u8 m_pad00[0x550];
    TargetEnt* (*GetTarget)(void* self);
};
struct EntBase { EntBaseVtbl* vtbl; };

struct FilterVtbl
{
    bool (*Accept)(void* self, TargetEnt* ent);
};
struct Filter { FilterVtbl* vtbl; };
} // namespace AgW3cEntities

using namespace AgW3cEntities;

extern "C"
{
extern void* g_14171c180;
extern void (*g_14171c188)(void* pool, void* node);

extern GlobalVars* g_pGlobals_14171F448;
extern EntObj* g_EntListPos_141F33F78[];
extern EntObj* g_EntListNeg_141FB3EF8[];
}

// @decomp va=0x1407221c0 symbol=PropDesc_SetFloatAndUnlink_1407221C0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void PropDesc_SetFloatAndUnlink_1407221C0(void* a, ListHead722* list, Desc722* desc, u32 key, float val)
{
    (void)a;
    Target722* tgt = desc->m_pTarget;
    Meta722* meta = tgt->m_pMeta;
    u16 idx = desc->m_wIdx;
    u16 row = desc->m_wRow;
    u32 off = meta->m_pEntriesB[meta->m_pEntriesA[idx].m_wBase + key].m_wOff;
    s32 strideOff = meta->m_pEntriesA[idx].m_wStride * row;
    *reinterpret_cast<float*>(reinterpret_cast<u8*>(tgt) + strideOff + off + desc->m_nOffset + 0x60) = val;

    Node722** prev = &list->m_pHead;
    for (Node722* cur = list->m_pHead; cur; cur = cur->m_pNext)
    {
        if (key == cur->m_wKey && cur->m_wIdx == desc->m_wIdx && cur->m_wRow == desc->m_wRow)
        {
            Node722* del = *prev;
            *prev = del->m_pNext;
            g_14171c188(&g_14171c180, del);
            break;
        }
        prev = &cur->m_pNext;
    }
}

// @decomp va=0x1408af6a0 symbol=CollectMatchingEntities_1408AF6A0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CollectMatchingEntities_1408AF6A0(
    TargetEnt** __restrict ppOut, s32* __restrict pOutCount, s32 maxCount, Filter* filter, u64 mask)
{
    for (s32 i = 1; i <= g_pGlobals_14171F448->m_nMaxClients; ++i)
    {
        if (i < 1 || i > g_pGlobals_14171F448->m_nMaxClients)
            continue;
        EntObj* slot;
        if (i <= -2)
            slot = *reinterpret_cast<EntObj**>(reinterpret_cast<u8*>(g_EntListNeg_141FB3EF8) - (static_cast<s64>(i) - 1) * 0x20);
        else if (i >= 0)
            slot = *reinterpret_cast<EntObj**>(reinterpret_cast<u8*>(g_EntListPos_141F33F78) + (static_cast<s64>(i) - 1) * 0x20);
        else
            continue;
        if (!slot)
            continue;
        EntBase* ent = static_cast<EntBase*>(slot->vtbl->GetEnt(slot));
        if (!ent)
            continue;
        TargetEnt* target = ent->vtbl->GetTarget(ent);
        if (!target || (target->m_nFlags58 & 1) || !(target->m_uMask9E8 & mask))
            continue;
        if (filter && !filter->vtbl->Accept(filter, target))
            continue;
        s32 idx = *pOutCount;
        if (idx >= maxCount)
            break;
        ppOut[idx] = target;
        *pOutCount = idx + 1;
    }
}
} // namespace ag_u2

// --- Merged from c_client_ops_49.cpp ---
namespace ag_u3 {
// Source Engine client entities: panel child lookups, Squirrel player/prop/key
// queries, material proxies, ASCII case-insensitive lookups, cursor activation,
// viewmodel access, and angle normalization (204-391 B).

namespace AgW5aClient
{
struct EntInfo
{
    void* m_pEntity;
    s32   m_SerialNumber;
    s32   m_pad0C;
    void* m_pPrev;
    void* m_pNext;
};

struct GlobalVarsLike
{
    double m_dblCurTime; // +0x00
    u8     m_pad08[0x2C];
    s32    m_maxClients; // +0x34
};

struct ConVarInt
{
    u8  m_pad00[0x6C];
    s32 m_nValue;
};

struct Obj16
{
    u64 a;
    u32 pad;
    u32 type;
};

struct SqRefVtbl
{
    void* m_pad00;
    void  (*Release)(void* self);
};

struct SqRefObj
{
    SqRefVtbl* vtbl;
    u32        m_nRefCount;
};

struct SqObj
{
    u32 type;
    u32 flags;
    union
    {
        s32       nVal;
        float     fVal;
        void*     pVal;
        SqRefObj* pRef;
    };
};

struct SqSharedState
{
    u8    m_pad00[0x4428];
    void* m_pErrorCb;
    u8    m_pad4430[0x08];
    s32   m_nError;
};

struct SQVM
{
    u8             m_pad00[0x58];
    SqObj*         m_pStackBase; // +0x58
    SqSharedState* m_pShared;    // +0x60
    u8             m_pad68[0x10];
    u32            m_nTop;       // +0x78
    u8             m_pad7C[0x0C];
    SqObj*         m_pStack;     // +0x88
};

struct EntRefVtbl
{
    u8    m_pad00[0x30];
    void* (*GetBase)(void* self);
};

struct EntRef
{
    EntRefVtbl* vtbl;
};

struct PlayerVtbl
{
    u8    m_pad00[0x550];
    void* (*GetPlayer)(void* self);
};

struct EntWrap
{
    PlayerVtbl* vtbl;
};

struct PlayerObj
{
    u8  m_pad00[0x3F0];
    s32 m_iTeamNum; // +0x3F0
    u8  m_pad3F4[0x33C];
    u8  m_bFlag730; // +0x730
};

struct SteamPlayer
{
    u8  m_pad00[0x2220];
    u64 m_uSteamID; // +0x2220
};

struct PropSurvival
{
    u8  m_pad00[0x1310];
    u16 m_wWeaponName; // +0x1310
    u16 m_pad1312;
    u32 m_nModBits;    // +0x1314
    u16 m_wWeaponIdx;  // +0x1318
};

struct WeaponModEntry
{
    s16 m_nNameIdx;
    u8  m_pad02[0x06];
};

struct WeaponInfo
{
    u8             m_pad00[0x2438];
    WeaponModEntry m_mods[1];
    u8             m_pad2440[0x4538 - 0x2440];
    u32            m_nModCount; // +0x4538
};

struct WeaponTableEntry
{
    u8          m_pad00[0x10];
    WeaponInfo* m_pInfo;
};

struct PanelVtbl0
{
    void* (*GetPanel)(void* self);
};

struct PanelObj
{
    PanelVtbl0* vtbl;
};

struct PanelChildVtbl
{
    void* m_pad00[0x9E8 / 8];
    void* (*GetSettings)(void* self);
};

struct PanelChild
{
    PanelChildVtbl* vtbl;
};

struct VGuiPanelMgrVtbl
{
    void* m_pad00[0x108 / 8];
    s32   (*GetChildCount)(void* self, void* panel);
    void* (*GetChild)(void* self, void* panel, s32 idx);
    void* m_pad118[(0x270 - 0x118) / 8];
    void* (*GetClient)(void* self, void* panel, const char* iface);
};

struct VGuiPanelMgr
{
    VGuiPanelMgrVtbl* vtbl;
};

struct IMaterialVarVtbl
{
    void* m_pad00[0x358 / 8];
    s32   (*GetInt)(void* self, u16 idx);
    float (*GetFloat)(void* self, u16 idx);
    void* m_pad368;
    void  (*GetVec2)(void* self, u16 idx, float* out);
    void  (*GetVec3)(void* self, u16 idx, float* out);
    void  (*GetVec4)(void* self, u16 idx, float* out);
};

struct IMaterialVar
{
    IMaterialVarVtbl* vtbl;
};

struct CMatProxyBase
{
    void*         vtbl;
    IMaterialVar* m_pResult;    // +0x08
    u16           m_nResultIdx; // +0x10
    u8            m_pad12[0x06];
    s32           m_nComponent; // +0x18
    u32           m_pad1C;
    u16           m_nSrc1Idx;   // +0x20
    u16           m_nSrc2Idx;   // +0x22
    s32           m_nSrc1Type;  // +0x24
    s32           m_nSrc2Type;  // +0x28
};

struct ProxyInputParam
{
    u8 m_data[0x18];
};

struct CEntitySpeedProxy
{
    u8              m_pad00[0x20];
    ProxyInputParam m_minResult;    // +0x20
    ProxyInputParam m_maxResult;    // +0x38
    ProxyInputParam m_maxSpeed;     // +0x50
    ProxyInputParam m_invertResult; // +0x68
};

struct IInputSysVtbl
{
    u8    m_pad00[0x40];
    void* (*GetCtx40)(void* self);
    void* m_pad48;
    void* m_pad50;
    void  (*Enable58)(void* self, void* ctx, bool);
};

struct IInputSys
{
    IInputSysVtbl* vtbl;
};

struct ISurfaceVtbl
{
    u8   m_pad00[0x228];
    void (*SetCursor228)(void* self, bool b);
};

struct ISurface
{
    ISurfaceVtbl* vtbl;
};

struct Item6F1Vtbl
{
    byte        pad00[0x38];
    const char* (*GetName)(void* self);
};

struct Item6F1
{
    Item6F1Vtbl* vtbl;
};

struct Mgr6F1
{
    byte      pad00[0x10];
    Item6F1** items;
    byte      pad18[0x10];
    int       count;
};

struct KeyNode
{
    char     szName[0x20];
    void*    pBind;
    KeyNode* pNext;
};

struct CInputObj
{
    byte     pad00[0x10];
    KeyNode* pKeys;
};

struct EffectNode
{
    const char* pszName;
    void*       pEffect;
    EffectNode* pNext;
};

struct ModNameEntry
{
    char szName[0x30];
};

struct CWeaponX
{
    u8  pad000[0x1434];
    s32 slot;
    u8  pad1438[0x280];
    u8* weaponData;
    u8  pad16c0[0x1146];
    u16 flags;
};

struct CPlayerView
{
    u8  pad0000[0x2848];
    u32 viewModelHandle;
    u8  pad284c[0x1246];
    u8  localView;
};

struct IVObj
{
    void** vtable;
};

struct CEntMat
{
    u8 pad000[0xb90];
    u8 frictionVal[16];
};
} // namespace AgW5aClient

using namespace AgW5aClient;

extern "C"
{
    extern EntInfo           g_EntityList_141f33f58[];
    extern GlobalVarsLike*   g_Globals_14171f448;
    extern VGuiPanelMgr*     g_VGuiPanelMgr_14d40b358;
    extern const char        g_PanelClientIface_167f4faf0[];
    extern u8                g_TypeDescPanel_1428825b0[];
    extern u8                g_TypeDescTarget_142883450[];
    extern WeaponTableEntry* g_WeaponTable_142327de8;
    extern const char**      g_ModNames_164c7c978;
    extern u8                g_CursorActive_1422c75d9;
    extern ConVarInt*        g_CursorCvar_1422cce88;
    extern u8                g_CursorState_14d4108bc;
    extern u8                g_CursorDisabled_14D410873;
    extern u8                g_CursorBlocked_14D4108BD;
    extern float             g_CursorTime_1422c7634;
    extern void*             g_CursorCtx_1422c7620;
    extern u8                g_CursorFlagA_1422c7638;
    extern u8                g_CursorFlagB_1422c7639;
    extern u8                g_CursorFlagC_1422c763a;
    extern IInputSys*        g_InputSystem_14d40b350;
    extern ISurface*         g_Surface_14d40b3b0;
    extern EffectNode*       g_EffectList_14d44bba8;
    extern int               g_ModCount_14d4eb6b8;
    extern ModNameEntry      g_ModEntries_14d4e6fc0[];
    extern void*             g_KeyMgr_16859e480;
    extern IVObj*            g_MaterialSystem_14d413e20;
    extern IVObj*            g_EngineMat_14171f270;

    extern void*      __RTDynamicCast_14119fa5c(void* inptr, s32 vfDelta, void* srcType, void* dstType, s32 isRef);
    extern const char* KV_GetString_140474ae0(void* kv, const char* key, const char* def);
    extern s32        V_stricmp_140466d30(const char* a, const char* b);
    extern void*      Panel_WrapA_1404d3930(void* p);
    extern void*      Panel_WrapB_1404d3a90(void* p);
    extern void       Sq_NewArray_141062040(SQVM* vm, s32 size);
    extern void       Sq_PushObject_141065150(SQVM* vm, Obj16 obj);
    extern void       Sq_PushString_141061a50(SQVM* vm, const char* s, s32 len);
    extern void       Sq_ArrayAppend_1410621f0(SQVM* vm, s32 idx);
    extern void       Sq_RaiseError_141055b50(void* cb, SQVM* vm);
    extern void       Sq_ThrowError_1408ddb70(const char* fmt, ...);
    extern Obj16*     GetScriptInstance_1407d9330(void* ent);
    extern bool       CheckTeam_14082d8a0(s32 filter, s32 team);
    extern void       Proxy_SetFloat_1406e7a50(void* self, float val);
    extern void       Proxy_SetVec4_1406e7c30(void* self, float x, float y, float z, float w);
    extern bool       Proxy_BaseInit_1406e7910(void* self, void* mat, void* kv);
    extern bool       Proxy_InitFloatParam_1406e74c0(ProxyInputParam* p, void* mat, void* kv, const char* name, bool req, float def);
    extern float      Proxy_GetFloatParam_1406e76a0(ProxyInputParam* p);
    extern bool       CheckKey_14088adf0(const char* name, u32* outId);
    extern void       QueryKey_140889920(void* mgr, const char* name, u32 id, s32* outVal);
    extern s32        GetViewMode_14066d190(CPlayerView* self);
    extern bool       IsInSpecialView_14066ce30(CPlayerView* self);
    extern void*      GetViewTarget_14066cf20(CPlayerView* self);
    extern CWeaponX*  GetActiveWeapon_1407d0870(CPlayerView* self);
    extern void*      Weapon_GetViewModel_140a358c0(CWeaponX* wpn);
}

static FORCEINLINE int CompareAsciiNoCase(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

static FORCEINLINE void* GetEntRefByIndex(s64 idx)
{
    if (idx <= -2)
        return g_EntityList_141f33f58[0x3FFE - idx].m_pEntity;
    if (idx >= 0)
        return g_EntityList_141f33f58[idx].m_pEntity;
    return nullptr;
}

static FORCEINLINE void* ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntInfo* info = &g_EntityList_141f33f58[static_cast<u16>(h)];
    if (info->m_SerialNumber != static_cast<s32>(h >> 16))
        return nullptr;
    return info->m_pEntity;
}

static FORCEINLINE PlayerObj* GetPlayerByIndex(s32 idx)
{
    if (idx < 1 || idx > g_Globals_14171f448->m_maxClients)
        return nullptr;
    EntRef* r = reinterpret_cast<EntRef*>(GetEntRefByIndex(idx));
    if (!r)
        return nullptr;
    EntWrap* w = reinterpret_cast<EntWrap*>(r->vtbl->GetBase(r));
    return w ? reinterpret_cast<PlayerObj*>(w->vtbl->GetPlayer(w)) : nullptr;
}

static FORCEINLINE void GetSqInt(SQVM* vm, s32 idx, s32* out)
{
    SqObj* o = &vm->m_pStackBase[idx];
    if (o->type & 0x04000000u)
        *out = (o->type == 0x05000004u) ? static_cast<s32>(o->fVal) : o->nVal;
}

static FORCEINLINE float SqArgFloat(const SqObj& o)
{
    return (o.type == 0x05000004u) ? o.fVal : static_cast<float>(o.nVal);
}

static FORCEINLINE bool MatchTeamFilter(u32 filterTeam, u32 entTeam)
{
    if (filterTeam == static_cast<u32>(-1))
        return true;
    if (filterTeam == static_cast<u32>(-2))
        return entTeam != 1;
    return filterTeam == entTeam;
}

static FORCEINLINE void SqPushObj(SQVM* vm, const SqObj& obj)
{
    u32 top = vm->m_nTop;
    vm->m_nTop = top + 1;
    SqObj* dst = &vm->m_pStack[top];
    if (dst->type & 0x08000000u)
    {
        SqRefObj* ref = dst->pRef;
        *dst = obj;
        if (--ref->m_nRefCount == 0)
            ref->vtbl->Release(ref);
    }
    else
    {
        *dst = obj;
    }
}

static FORCEINLINE s32 SqEpilogue(SQVM* vm, s32 ret)
{
    SqSharedState* ss = vm->m_pShared;
    if (ss->m_nError == 0)
        return ret;
    Sq_RaiseError_141055b50(ss->m_pErrorCb, vm);
    return -1;
}

static FORCEINLINE void ReadMatVarVec4(IMaterialVar* mat, u16 idx, s32 type, float out[4])
{
    switch (type)
    {
    case 0:
    {
        float v = static_cast<float>(mat->vtbl->GetInt(mat, idx));
        out[0] = v; out[1] = v; out[2] = v; out[3] = v;
        break;
    }
    case 1:
    {
        float v = mat->vtbl->GetFloat(mat, idx);
        out[0] = v; out[1] = v; out[2] = v; out[3] = v;
        break;
    }
    case 2:
        mat->vtbl->GetVec2(mat, idx, out);
        out[2] = 0.0f; out[3] = 0.0f;
        break;
    case 3:
        mat->vtbl->GetVec3(mat, idx, out);
        out[3] = 0.0f;
        break;
    case 4:
        mat->vtbl->GetVec4(mat, idx, out);
        break;
    default:
        break;
    }
}

// =========================================================================
// Panel child command lookup helpers (277-311 B)
// =========================================================================

// @decomp va=0x14093d650 symbol=Panel_FindChildByCmdA_14093D650 status=cleaned name=sub_14093d650 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Panel_FindChildByCmdA_14093D650(PanelObj* self, const char* cmd)
{
    for (s32 i = 0; ; ++i)
    {
        VGuiPanelMgr* mgr = g_VGuiPanelMgr_14d40b358;
        s32 count = mgr ? mgr->vtbl->GetChildCount(mgr, self->vtbl->GetPanel(self)) : 0;
        if (i >= count)
            break;
        mgr = g_VGuiPanelMgr_14d40b358;
        VGuiPanelMgrVtbl* vtbl = mgr->vtbl;
        void* child = vtbl->GetChild(mgr, self->vtbl->GetPanel(self), i);
        void* client = vtbl->GetClient(mgr, child, g_PanelClientIface_167f4faf0);
        PanelChild* pc = reinterpret_cast<PanelChild*>(
            __RTDynamicCast_14119fa5c(client, 0, g_TypeDescPanel_1428825b0, g_TypeDescTarget_142883450, 0));
        if (!pc)
            continue;
        void* settings = pc->vtbl->GetSettings(pc);
        if (!settings)
            continue;
        const char* val = KV_GetString_140474ae0(settings, "command", nullptr);
        if (val && val[0] && cmd && V_stricmp_140466d30(cmd, val) == 0)
            return __RTDynamicCast_14119fa5c(Panel_WrapA_1404d3930(pc), 0, g_TypeDescPanel_1428825b0, g_TypeDescTarget_142883450, 0);
    }
    return nullptr;
}

// @decomp va=0x14093d790 symbol=Panel_FindChildByCmdB_14093D790 status=cleaned name=sub_14093d790 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Panel_FindChildByCmdB_14093D790(PanelObj* self, const char* cmd)
{
    for (s32 i = 0; ; ++i)
    {
        VGuiPanelMgr* mgr = g_VGuiPanelMgr_14d40b358;
        s32 count = mgr ? mgr->vtbl->GetChildCount(mgr, self->vtbl->GetPanel(self)) : 0;
        if (i >= count)
            break;
        mgr = g_VGuiPanelMgr_14d40b358;
        VGuiPanelMgrVtbl* vtbl = mgr->vtbl;
        void* child = vtbl->GetChild(mgr, self->vtbl->GetPanel(self), i);
        void* client = vtbl->GetClient(mgr, child, g_PanelClientIface_167f4faf0);
        PanelChild* pc = reinterpret_cast<PanelChild*>(
            __RTDynamicCast_14119fa5c(client, 0, g_TypeDescPanel_1428825b0, g_TypeDescTarget_142883450, 0));
        if (!pc)
            continue;
        void* settings = pc->vtbl->GetSettings(pc);
        if (!settings)
            continue;
        const char* val = KV_GetString_140474ae0(settings, "command", nullptr);
        if (val && val[0] && cmd && V_stricmp_140466d30(cmd, val) == 0)
            return __RTDynamicCast_14119fa5c(Panel_WrapB_1404d3a90(pc), 0, g_TypeDescPanel_1428825b0, g_TypeDescTarget_142883450, 0);
    }
    return nullptr;
}

// @decomp va=0x14093d530 symbol=Panel_FindChildByCmdRaw_14093D530 status=cleaned name=sub_14093d530 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Panel_FindChildByCmdRaw_14093D530(PanelObj* self, const char* cmd)
{
    for (s32 i = 0; ; ++i)
    {
        VGuiPanelMgr* mgr = g_VGuiPanelMgr_14d40b358;
        s32 count = mgr ? mgr->vtbl->GetChildCount(mgr, self->vtbl->GetPanel(self)) : 0;
        if (i >= count)
            break;
        mgr = g_VGuiPanelMgr_14d40b358;
        VGuiPanelMgrVtbl* vtbl = mgr->vtbl;
        void* child = vtbl->GetChild(mgr, self->vtbl->GetPanel(self), i);
        void* client = vtbl->GetClient(mgr, child, g_PanelClientIface_167f4faf0);
        PanelChild* pc = reinterpret_cast<PanelChild*>(
            __RTDynamicCast_14119fa5c(client, 0, g_TypeDescPanel_1428825b0, g_TypeDescTarget_142883450, 0));
        if (!pc)
            continue;
        void* settings = pc->vtbl->GetSettings(pc);
        if (!settings)
            continue;
        const char* val = KV_GetString_140474ae0(settings, "command", nullptr);
        if (val && val[0] && cmd && V_stricmp_140466d30(cmd, val) == 0)
            return pc;
    }
    return nullptr;
}

// =========================================================================
// Squirrel native bindings (222-391 B)
// =========================================================================

// @decomp va=0x140883af0 symbol=C_PropSurvival_GetMods_140883AF0 status=cleaned name=sub_140883af0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 C_PropSurvival_GetMods_140883AF0(PropSurvival* self, SQVM* vm)
{
    Sq_NewArray_141062040(vm, 0);
    if (self->m_wWeaponName == 0xFFu)
    {
        Sq_ThrowError_1408ddb70("Attempted to perform GetMods on a survival prop with no weapon name. Make sure to call SetWeaponName on the prop");
        return 1;
    }
    WeaponInfo* info = g_WeaponTable_142327de8[self->m_wWeaponIdx].m_pInfo;
    for (size_t i = 0; i < info->m_nModCount; ++i)
    {
        if (self->m_nModBits & (1u << i))
        {
            Sq_PushString_141061a50(vm, g_ModNames_164c7c978[info->m_mods[i].m_nNameIdx], -1);
            Sq_ArrayAppend_1410621f0(vm, -2);
        }
    }
    return 1;
}

// @decomp va=0x1408ef120 symbol=Sq_GetPlayersByTeam_1408EF120 status=cleaned name=sub_1408ef120 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Sq_GetPlayersByTeam_1408EF120(SQVM* vm)
{
    s32 team;
    GetSqInt(vm, 1, &team);
    Sq_NewArray_141062040(vm, 0);
    for (s32 i = 1; i <= g_Globals_14171f448->m_maxClients; ++i)
    {
        PlayerObj* p = GetPlayerByIndex(i);
        if (!p || !MatchTeamFilter(team, p->m_iTeamNum) || p->m_bFlag730)
            continue;
        Obj16* obj = GetScriptInstance_1407d9330(p);
        if (!obj)
            continue;
        Sq_PushObject_141065150(vm, *obj);
        Sq_ArrayAppend_1410621f0(vm, -2);
    }
    return SqEpilogue(vm, 1);
}

// @decomp va=0x1408ef2b0 symbol=Sq_GetPlayersByTeamFunc_1408EF2B0 status=cleaned name=sub_1408ef2b0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Sq_GetPlayersByTeamFunc_1408EF2B0(SQVM* vm)
{
    s32 team;
    GetSqInt(vm, 1, &team);
    Sq_NewArray_141062040(vm, 0);
    for (s32 i = 1; i <= g_Globals_14171f448->m_maxClients; ++i)
    {
        PlayerObj* p = GetPlayerByIndex(i);
        if (!p || !CheckTeam_14082d8a0(team, p->m_iTeamNum) || p->m_bFlag730)
            continue;
        Obj16* obj = GetScriptInstance_1407d9330(p);
        if (!obj)
            continue;
        Sq_PushObject_141065150(vm, *obj);
        Sq_ArrayAppend_1410621f0(vm, -2);
    }
    return SqEpilogue(vm, 1);
}

struct ScriptVectorArgument
{
    u32 type;
    float x, y, z;
};

struct Vec4Color
{
    s32   zero;
    float r, g, b;
    float x, y, z;
};

extern "C" IVObj g_ColorManager_1422DAFE0;

// @decomp va=0x1407b1f90 symbol=SqSetColorVec_1407B1F90 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SqSetColorVec_1407B1F90(SQVM* vm)
{
    SqObj* args = vm->m_pStackBase;
    float b = SqArgFloat(args[3]);
    float g = SqArgFloat(args[2]);
    float r = SqArgFloat(args[1]);
    {
        Vec4Color color;
        color.zero = 0;
        color.r = r;
        color.g = g;
        color.b = b;
        const auto& v = reinterpret_cast<const ScriptVectorArgument&>(args[4]);
        color.x = v.x;
        color.y = v.y;
        color.z = v.z;
        reinterpret_cast<void(*)(IVObj*, Vec4Color*)>(g_ColorManager_1422DAFE0.vtable[3])(&g_ColorManager_1422DAFE0, &color);
    }
    return SqEpilogue(vm, 0);
}

// @decomp va=0x1408fc2b0 symbol=SqQueryKeyInt_1408FC2B0 status=cleaned name=sub_1408fc2b0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SqQueryKeyInt_1408FC2B0(SQVM* vm)
{
    const char* name = static_cast<const char*>(vm->m_pStackBase[1].pVal) + 0x40;
    u32 id;
    s32 val;
    if (!CheckKey_14088adf0(name, &id))
    {
        val = 0;
    }
    else
    {
        s32 out = 0;
        QueryKey_140889920(g_KeyMgr_16859e480, name, id, &out);
        val = out;
    }
    SqObj obj;
    obj.type = 0x5000002u;
    obj.flags = 0;
    obj.pVal = nullptr;
    obj.nVal = val;
    SqPushObj(vm, obj);
    return SqEpilogue(vm, 1);
}

#pragma float_control(push)
#pragma float_control(precise, on)
// @decomp va=0x1408f76d0 symbol=AngleNormalize_1408F76D0 status=cleaned name=sub_1408f76d0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 AngleNormalize_1408F76D0(SQVM* vm)
{
    float angle = SqArgFloat(vm->m_pStackBase[1]);
    angle = fmodf(angle, 360.0f);
    if (angle > 180.0f)
        angle -= 360.0f;
    else if (angle < -180.0f)
        angle += 360.0f;
    SqObj obj;
    obj.type = 0x5000004u;
    obj.flags = 0;
    obj.pVal = nullptr;
    obj.fVal = angle;
    SqPushObj(vm, obj);
    return SqEpilogue(vm, 1);
}
#pragma float_control(pop)

// =========================================================================
// Material proxies (238-277 B)
// =========================================================================

// @decomp va=0x1407081b0 symbol=CFracProxy_OnBind_1407081B0 status=cleaned name=CFracProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void CFracProxy_OnBind_1407081B0(CMatProxyBase* self)
{
    float v[4];
    ReadMatVarVec4(self->m_pResult, self->m_nSrc1Idx, self->m_nSrc1Type, v);
    for (s32 i = 0; i < 4; ++i)
        v[i] -= static_cast<float>(static_cast<s32>(v[i]));
    if (self->m_nComponent >= 0)
        Proxy_SetFloat_1406e7a50(self, v[0]);
    else
        Proxy_SetVec4_1406e7c30(self, v[0], v[1], v[2], v[3]);
}

// @decomp va=0x140708310 symbol=CIntProxy_OnBind_140708310 status=cleaned name=CIntProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void CIntProxy_OnBind_140708310(CMatProxyBase* self)
{
    float v[4];
    ReadMatVarVec4(self->m_pResult, self->m_nSrc1Idx, self->m_nSrc1Type, v);
    for (s32 i = 0; i < 4; ++i)
        v[i] = static_cast<float>(static_cast<s32>(v[i]));
    if (self->m_nComponent >= 0)
        Proxy_SetFloat_1406e7a50(self, v[0]);
    else
        Proxy_SetVec4_1406e7c30(self, v[0], v[1], v[2], v[3]);
}

#pragma float_control(push)
#pragma float_control(precise, on)
// @decomp va=0x14073b830 symbol=CEntitySpeedProxy_Init_14073B830 status=cleaned name=CEntitySpeedProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CEntitySpeedProxy_Init_14073B830(CEntitySpeedProxy* self, void* mat, void* kv)
{
    if (!Proxy_BaseInit_1406e7910(self, mat, kv))
        return false;
    if (!Proxy_InitFloatParam_1406e74c0(&self->m_minResult, mat, kv, "minResult", true, 0.0f))
        return false;
    if (!Proxy_InitFloatParam_1406e74c0(&self->m_maxResult, mat, kv, "maxResult", true, 1.0f))
        return false;
    if (!Proxy_InitFloatParam_1406e74c0(&self->m_maxSpeed, mat, kv, "maxSpeed", true, 350.0f))
        return false;
    if (Proxy_GetFloatParam_1406e76a0(&self->m_maxSpeed) == 0.0f)
        return false;
    return Proxy_InitFloatParam_1406e74c0(&self->m_invertResult, mat, kv, "invertResult", true, 0.0f) ? true : false;
}
#pragma float_control(pop)

// =========================================================================
// Client lookup, cursor mode, and viewmodel accessors (204-211 B)
// =========================================================================

// @decomp va=0x1405c20b0 symbol=FindClientBySteamID_1405C20B0 status=cleaned name=sub_1405c20b0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 FindClientBySteamID_1405C20B0(void* /*self*/, u64 steamID)
{
    for (s32 i = 1; i <= g_Globals_14171f448->m_maxClients; ++i)
    {
        if (i < 1 || i > g_Globals_14171f448->m_maxClients)
            continue;
        EntRef* r = reinterpret_cast<EntRef*>(GetEntRefByIndex(i));
        if (!r)
            continue;
        EntWrap* w = reinterpret_cast<EntWrap*>(r->vtbl->GetBase(r));
        if (!w)
            continue;
        SteamPlayer* p = reinterpret_cast<SteamPlayer*>(w->vtbl->GetPlayer(w));
        if (p && p->m_uSteamID == steamID)
            return i - 1;
    }
    return -1;
}

// @decomp va=0x1405c18c0 symbol=ActivateCursorMode_1405C18C0 status=cleaned name=sub_1405c18c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void ActivateCursorMode_1405C18C0()
{
    if (g_CursorActive_1422c75d9 || !g_CursorCvar_1422cce88->m_nValue || g_CursorDisabled_14D410873 || g_CursorBlocked_14D4108BD)
        return;
    g_CursorActive_1422c75d9 = 1;
    g_CursorTime_1422c7634 = static_cast<float>(g_Globals_14171f448->m_dblCurTime);
    void* ctx = g_InputSystem_14d40b350->vtbl->GetCtx40(g_InputSystem_14d40b350);
    g_CursorCtx_1422c7620 = ctx;
    g_InputSystem_14d40b350->vtbl->Enable58(g_InputSystem_14d40b350, ctx, true);
    g_Surface_14d40b3b0->vtbl->SetCursor228(g_Surface_14d40b3b0, true);
    g_CursorState_14d4108bc = 1;
    g_CursorState_14d4108bc = 1;
    g_CursorFlagA_1422c7638 = g_CursorFlagB_1422c7639 ? g_CursorFlagA_1422c7638 : 1;
    if (g_CursorFlagC_1422c763a)
    {
        g_CursorFlagA_1422c7638 = 0;
        g_CursorFlagC_1422c763a = 0;
    }
}

// @decomp va=0x140860e70 symbol=C_Player_GetViewModel_140860E70 status=cleaned name=sub_140860e70 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Player_GetViewModel_140860E70(CPlayerView* self)
{
    if (self->localView)
    {
        s32 mode = GetViewMode_14066d190(self);
        if ((mode & 0xFFFFFFFA) == 0 && mode != 1 && !IsInSpecialView_14066ce30(self))
        {
            if (GetViewMode_14066d190(self) == 5)
            {
                void* target = GetViewTarget_14066cf20(self);
                if (target)
                    reinterpret_cast<void(*)(void*)>((*static_cast<void***>(target))[0x550 / 8])(target);
            }
            void* vm = ResolveHandle(self->viewModelHandle);
            if (vm)
                return vm;
        }
    }
    CWeaponX* wpn = GetActiveWeapon_1407d0870(self);
    if (wpn)
    {
        s32 slot = wpn->slot;
        if ((slot >= 0 && wpn->weaponData[static_cast<size_t>(slot) * 256 + 0x581d8]) || wpn->flags != 0)
            self = static_cast<CPlayerView*>(Weapon_GetViewModel_140a358c0(wpn));
    }
    return self;
}

// =========================================================================
// ASCII case-insensitive lookup family (234-309 B)
// =========================================================================

// @decomp va=0x1406f1780 symbol=Mgr6F1_FindByName_1406F1780 status=cleaned name=sub_1406f1780 subsys=client_entities
extern "C" DECOMP_NOINLINE Item6F1* Mgr6F1_FindByName_1406F1780(Mgr6F1* self, const char* name)
{
    for (int i = 0; i < self->count; ++i)
    {
        if (!CompareAsciiNoCase(self->items[i]->vtbl->GetName(self->items[i]), name))
            return self->items[i];
    }
    return nullptr;
}

// @decomp va=0x1406fe470 symbol=CInput_FindKey_1406FE470 status=cleaned name=CInput::FindKey subsys=client_entities
extern "C" DECOMP_NOINLINE void* CInput_FindKey_1406FE470(CInputObj* self, const char* name)
{
    for (KeyNode* k = self->pKeys; k; k = k->pNext)
    {
        if (!CompareAsciiNoCase(name, k->szName))
            return k->pBind;
    }
    return nullptr;
}

// @decomp va=0x140744ac0 symbol=CScreenSpaceEffectManager_GetEffect_140744AC0 status=cleaned name=CScreenSpaceEffectManager::GetScreenSpaceEffect subsys=client_entities
extern "C" DECOMP_NOINLINE void* CScreenSpaceEffectManager_GetEffect_140744AC0(void* /*self*/, const char* name)
{
    for (EffectNode* e = g_EffectList_14d44bba8; e; e = e->pNext)
    {
        if (!CompareAsciiNoCase(e->pszName, name))
            return e->pEffect;
    }
    return nullptr;
}

// @decomp va=0x1408e1ce0 symbol=FindModByName_1408E1CE0 status=cleaned name=sub_1408e1ce0 subsys=client_entities
extern "C" DECOMP_NOINLINE int FindModByName_1408E1CE0(const char* name)
{
    if (!name[0])
        return -1;
    for (int i = 0; i < g_ModCount_14d4eb6b8; ++i)
    {
        if (!CompareAsciiNoCase(g_ModEntries_14d4e6fc0[i].szName, name))
            return i;
    }
    return -1;
}

// @decomp va=0x14090a270 symbol=Ent_UpdateAnimatedFriction_14090A270 status=cleaned name=sub_14090a270 subsys=client_entities
extern "C" DECOMP_NOINLINE void Ent_UpdateAnimatedFriction_14090A270(CEntMat* self)
{
    void* mat = reinterpret_cast<void*(*)(IVObj*)>(g_MaterialSystem_14d413e20->vtable[0x28 / 8])(g_MaterialSystem_14d413e20);
    if (!mat)
        return;
    IVObj* iter = reinterpret_cast<IVObj*(*)(IVObj*, void*)>(g_EngineMat_14171f270->vtable[0x78 / 8])(g_EngineMat_14171f270, mat);
    while (!reinterpret_cast<bool(*)(IVObj*)>(iter->vtable[0x10 / 8])(iter))
    {
        const char* name = reinterpret_cast<const char*(*)(IVObj*)>(iter->vtable[0x08 / 8])(iter);
        if (CompareAsciiNoCase(name, "animatedfriction") == 0)
            reinterpret_cast<void(*)(IVObj*, void*, s32)>(iter->vtable[0x58 / 8])(iter, self->frictionVal, 0);
        else
            reinterpret_cast<void(*)(IVObj*)>(iter->vtable[0x40 / 8])(iter);
    }
    reinterpret_cast<void(*)(IVObj*, IVObj*)>(g_EngineMat_14171f270->vtable[0x88 / 8])(g_EngineMat_14171f270, iter);
}
} // namespace ag_u3

// --- Merged from c_client_ops_5.cpp ---
namespace ag_u4 {
// Client modal panel hide and unpause handling.

namespace ClientModalPanelHide
{
struct GameRulesState
{
    u8 m_pad00[0x3c];
    s32 m_nMode;              // +0x3c
};

struct IPanelVtbl
{
    u64 (*GetVPanel)(void* self);                 // +0x00
    u8 m_pad08[0x128];
    void (*SetVisible)(void* self, bool visible); // +0x130
    bool (*IsVisible)(void* self);                // +0x138
};

struct IPanel
{
    IPanelVtbl* vtbl;
    u8 m_pad08[0x3b0];
    u64 m_hPrevFocus;         // +0x3b8
    u8 m_bHasFocus;           // +0x3c0
    u8 m_pad3c1[0x07];
    u64 m_hAppModal;          // +0x3c8
};

struct IInputVtbl
{
    u8 m_pad00[0xb0];
    void (*SetAppModalSurface)(void* self, u64 vpanel); // +0xb0
    void (*ReleaseAppModalSurface)(void* self);         // +0xb8
};

struct IInput
{
    IInputVtbl* vtbl;
};

struct IGameUIVtbl
{
    u8 m_pad00[0x38];
    void (*OnUnpause)(void* self);                // +0x38
};

struct IGameUI
{
    IGameUIVtbl* vtbl;
};

struct IEngineUIVtbl
{
    u8 m_pad00[0xb8];
    void (*ClientCmd)(void* self, const char* cmd); // +0xb8
    u8 m_padc0[0x568];
    bool (*IsInGame)(void* self);                   // +0x628
};

struct IEngineUI
{
    IEngineUIVtbl* vtbl;
};

struct PanelStack
{
    IPanel** m_pMemory;
    u8 m_pad08[0x10];
    s32 m_Size;
};

extern "C" u8 g_bUpdatingModal_14D46CBD9;
extern "C" PanelStack g_ModalStack_1647B5680;
extern "C" IPanel* g_pTopModal_1422C75F8;
extern "C" void* g_pPauseCheck_14D4DCFE8;
extern "C" IGameUI* g_pGameUI_14D4EC358;
extern "C" IEngineUI* g_pEngineUI_14D415040;
extern "C" GameRulesState* g_pGameMode_14171F448;
extern "C" IInput* g_pInput_14D40B3B8;

extern "C" bool ShouldSkipPause_14092B0E0(void* obj);
extern "C" void ModalDeactivate_140786680(IPanel* panel);
} // namespace ClientModalPanelHide

using namespace ClientModalPanelHide;

// @decomp va=0x1407868b0 symbol=ModalPanel_Hide_1407868B0 status=cleaned name=ModalPanel::Hide subsys=client_entities
extern "C" DECOMP_NOINLINE void ModalPanel_Hide_1407868B0(IPanel* self)
{
    g_bUpdatingModal_14D46CBD9 = 1;
    if (self->m_bHasFocus)
    {
        g_pInput_14D40B3B8->vtbl->ReleaseAppModalSurface(g_pInput_14D40B3B8);
        self->m_hAppModal = 0;
    }
    self->m_hPrevFocus = 0xFFFFFFFFFFFFFFFFull;
    ModalDeactivate_140786680(self);

    if (self->vtbl->IsVisible(self))
    {
        self->vtbl->SetVisible(self, false);

        s32 found = -1;
        for (s32 i = 0; i < g_ModalStack_1647B5680.m_Size; ++i)
        {
            if (g_ModalStack_1647B5680.m_pMemory[i] == self)
            {
                found = i;
                break;
            }
        }
        if (found != -1 && g_ModalStack_1647B5680.m_Size > 0)
        {
            s32 last = g_ModalStack_1647B5680.m_Size - 1;
            if (found != last)
                g_ModalStack_1647B5680.m_pMemory[found] = g_ModalStack_1647B5680.m_pMemory[last];
            --g_ModalStack_1647B5680.m_Size;
        }

        if (g_ModalStack_1647B5680.m_Size <= 0)
        {
            if (!ShouldSkipPause_14092B0E0(g_pPauseCheck_14D4DCFE8))
            {
                g_pGameUI_14D4EC358->vtbl->OnUnpause(g_pGameUI_14D4EC358);
                if (g_pEngineUI_14D415040->vtbl->IsInGame(g_pEngineUI_14D415040) &&
                    g_pGameMode_14171F448 && g_pGameMode_14171F448->m_nMode == 3)
                {
                    g_pEngineUI_14D415040->vtbl->ClientCmd(g_pEngineUI_14D415040, "unpause nomsg");
                }
            }
        }

        if (g_ModalStack_1647B5680.m_Size > 0)
        {
            IPanel* top = g_ModalStack_1647B5680.m_pMemory[g_ModalStack_1647B5680.m_Size - 1];
            g_pTopModal_1422C75F8 = top;
            if (top->m_bHasFocus)
            {
                IInput* input = g_pInput_14D40B3B8;
                input->vtbl->SetAppModalSurface(input, top->vtbl->GetVPanel(top));
            }
        }
    }
    g_bUpdatingModal_14D46CBD9 = 0;
}
} // namespace ag_u4

// --- Merged from c_client_ops_50.cpp ---
namespace ag_u5 {
// Source Engine: Compact client weapons_and_combat leaf helpers.

struct Ent_w6ccw { void (**vtable)(); u8 pad[0x12f8]; u32 hOwner; };
struct EntInfo_w6ccw { void* ent; s32 serial; u8 pad[0x14]; };
struct ListCli_w6ccw { u8 pad[0x1458]; s32 count; u32 handles[1]; };

extern "C" {
    extern EntInfo_w6ccw g_EntityList_1f33f58[];
    DECOMP_NOINLINE void Sub_7d06c0(void* ownerData, Ent_w6ccw* self);
}

static FORCEINLINE void* ResolveCli_w6ccw(u32 h)
{
    if (h == ~0u)
        return nullptr;
    EntInfo_w6ccw* info = &g_EntityList_1f33f58[static_cast<u16>(h)];
    return (info->serial == static_cast<s32>(h >> 16)) ? info->ent : nullptr;
}

// @decomp va=0x140a25f00 symbol=ClientWep_NotifyOwner_a25f00 status=cleaned name=sub_140a25f00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWep_NotifyOwner_a25f00(Ent_w6ccw* self)
{
    u32 h = self->hOwner;
    Ent_w6ccw* owner = (h != ~0u && g_EntityList_1f33f58[static_cast<u16>(h)].serial == static_cast<s32>(h >> 16))
        ? static_cast<Ent_w6ccw*>(g_EntityList_1f33f58[static_cast<u16>(h)].ent)
        : nullptr;
    typedef void* (*Fn)(Ent_w6ccw*);
    void* data = reinterpret_cast<Fn>(owner->vtable[0x848 / 8])(owner);
    Sub_7d06c0(data, self);
}

// @decomp va=0x1409f8f80 symbol=CliList_FindEnt_9f8f80 status=cleaned name=sub_1409f8f80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CliList_FindEnt_9f8f80(ListCli_w6ccw* self, Ent_w6ccw* ent)
{
    typedef Ent_w6ccw* (*Fn)(Ent_w6ccw*);
    Ent_w6ccw* root = reinterpret_cast<Fn>(ent->vtable[0x3b0 / 8])(ent);
    Ent_w6ccw* target = root ? root : ent;
    for (s32 i = 0; i < self->count; ++i)
    {
        if (ResolveCli_w6ccw(self->handles[i]) == target)
            return i;
    }
    return -1;
}
} // namespace ag_u5

// --- Merged from c_client_ops_51.cpp ---
namespace ag_u6 {
// Client entity exact-matched utility helpers: list cleanup, heap ops, handle lookups, and ref release.

namespace
{
struct IMemAlloc_hx
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct UtlMem_hx
{
    void* m_pMemory;
    s64   m_nAllocCount;
    s64   m_nGrowSize;

    void Purge(IMemAlloc_hx*& gAlloc, IMemAlloc_hx* (*createFn)())
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc_hx* pAlloc = gAlloc;
                void* pMem = m_pMemory;
                if (!pAlloc)
                {
                    pAlloc = createFn();
                    pMem = m_pMemory;
                    gAlloc = pAlloc;
                }
                pAlloc->Free(pMem);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }
};

struct EntInfo_hx
{
    void* m_pEntity;
    s32   m_SerialNumber;
    s32   m_pad0C;
    void* m_pPrev;
    void* m_pNext;
};
static_assert(sizeof(EntInfo_hx) == 0x20, "EntInfo size");

struct HeapItem_hx
{
    s32 lo;
    s32 hi;
};

struct Iface_hx
{
    void** vtbl;
};

extern "C" {
    extern IMemAlloc_hx* g_pMemAlloc_hx;
    IMemAlloc_hx* CreateGlobalMemAlloc_hx();
    extern EntInfo_hx g_EntList_hx[1];

    void sub_1406207f0(void* item);
    void sub_1406b3190(void* self);
    u8 sub_1407d1380(void* self);
    void** sub_140736c00(void** out);
}

static __forceinline void* EntGetRaw_hx(u32 raw)
{
    if (raw == 0xFFFFFFFFu)
        return nullptr;
    EntInfo_hx* info = &g_EntList_hx[static_cast<u16>(raw)];
    if (info->m_SerialNumber == static_cast<s32>(raw >> 16))
        return info->m_pEntity;
    return nullptr;
}

static __forceinline bool HeapLess_hx(const HeapItem_hx& a, const HeapItem_hx& b)
{
    if (a.hi != b.hi)
        return a.hi < b.hi;
    return a.lo < b.lo;
}
} // namespace

// @decomp va=0x1405ecb60 size=189 status=cleaned symbol=ClearList_5ecb60
struct ListNode_5ecb60_hx
{
    void* item;
    u16 prev;
    u16 next;
    u32 pad;
};
static_assert(sizeof(ListNode_5ecb60_hx) == 0x10, "ListNode size");

struct List_5ecb60_hx
{
    UtlMem_hx m_mem;
    u16 m_head;
    u16 m_tail;
    u16 m_firstFree;
    u16 m_count;
    u16 m_numItems;
    u16 m_maxElem;
    u32 pad24;
    void* m_pElements;
};

struct Obj_5ecb60_hx
{
    u8 pad00[0xFB0];
    List_5ecb60_hx m_list;
};

extern "C" DECOMP_NOINLINE void ClearList_5ecb60(Obj_5ecb60_hx* self)
{
    for (u16 idx = self->m_list.m_head; idx != 0xFFFF; idx = static_cast<ListNode_5ecb60_hx*>(self->m_list.m_mem.m_pMemory)[idx].next)
    {
        sub_1406207f0(static_cast<ListNode_5ecb60_hx*>(self->m_list.m_mem.m_pMemory)[idx].item);
    }
    List_5ecb60_hx* list = &self->m_list;
    sub_1406b3190(list);
    list->m_mem.Purge(g_pMemAlloc_hx, CreateGlobalMemAlloc_hx);
    list->m_firstFree = 0xFFFF;
    list->m_pElements = list->m_mem.m_pMemory;
    list->m_numItems = 0;
    list->m_maxElem = 0xFFFF;
}

// @decomp va=0x140890cf0 size=189 status=cleaned symbol=CallPrevHistory_890cf0
struct HistEnt_890cf0_hx
{
    u8 pad00[0x14C0];
    u32 m_handles14C0[8];
    s32 m_nHead14E0;
    s32 m_nCount14E4;
};

extern "C" DECOMP_NOINLINE void* CallPrevHistory_890cf0(HistEnt_890cf0_hx* self, void* target)
{
    for (s32 i = self->m_nCount14E4 - 1; i > 0; --i)
    {
        s32 idx = (self->m_nHead14E0 + i) % 8;
        if (EntGetRaw_hx(self->m_handles14C0[idx]) == target)
        {
            s32 prevIdx = (idx == 0) ? 7 : (idx - 1);
            Iface_hx* prev = static_cast<Iface_hx*>(EntGetRaw_hx(self->m_handles14C0[prevIdx]));
            if (!prev)
                return nullptr;
            using Fn = void* (__fastcall*)(Iface_hx*);
            return reinterpret_cast<Fn>(prev->vtbl[0x570 / 8])(prev);
        }
    }
    return nullptr;
}

// @decomp va=0x14084bae0 size=241 status=cleaned symbol=AdjustHeap_84bae0
extern "C" DECOMP_NOINLINE void AdjustHeap_84bae0(HeapItem_hx* arr, s64 hole, s64 bottom, const HeapItem_hx* val)
{
    s64 top = hole;
    s64 idx = hole;
    const s64 half = (bottom - 1) >> 1;
    while (idx < half)
    {
        idx = 2 * idx + 2;
        if (HeapLess_hx(arr[idx], arr[idx - 1]))
            --idx;
        arr[hole] = arr[idx];
        hole = idx;
    }
    if (idx == half && (bottom & 1) == 0)
    {
        arr[hole] = arr[bottom - 1];
        hole = bottom - 1;
    }
    while (top < hole)
    {
        s64 parent = (hole - 1) >> 1;
        if (!HeapLess_hx(arr[parent], *val))
            break;
        arr[hole] = arr[parent];
        hole = parent;
    }
    arr[hole] = *val;
}

// @decomp va=0x14084bbe0 size=109 status=cleaned symbol=Med3_84bbe0
extern "C" DECOMP_NOINLINE void Med3_84bbe0(HeapItem_hx* first, HeapItem_hx* mid, HeapItem_hx* last)
{
    if (HeapLess_hx(*mid, *first))
    {
        HeapItem_hx tmp = *mid;
        *mid = *first;
        *first = tmp;
    }
    if (HeapLess_hx(*last, *mid))
    {
        HeapItem_hx tmp = *last;
        *last = *mid;
        *mid = tmp;
        if (HeapLess_hx(*mid, *first))
        {
            HeapItem_hx tmp2 = *mid;
            *mid = *first;
            *first = tmp2;
        }
    }
}

// @decomp va=0x140870860 size=106 status=cleaned symbol=CheckTargetFlag_870860
struct Obj_870860_hx
{
    u8 pad00[0xA2E];
    u8 bA2E;
};

struct Owner_870860_hx
{
    u8 pad00[0x2A4C];
    s32 m_nState2A4C;
    u8 pad2A50[0x6EC];
    u32 m_hTarget313C;
};

extern "C" DECOMP_NOINLINE bool CheckTargetFlag_870860(Owner_870860_hx* self)
{
    if (self->m_nState2A4C != 1)
        return false;
    if (sub_1407d1380(self) != 3)
        return false;
    return static_cast<Obj_870860_hx*>(EntGetRaw_hx(self->m_hTarget313C))->bA2E != 0;
}

// @decomp va=0x140867c00 size=67 status=cleaned symbol=GetSlotWeapon_867c00
struct Player_867c00_hx
{
    u8 pad00[0x16B8];
    u32 m_hWeapons16B8[9];
    u8 pad16DC[0x38];
    s8 m_slots1714[4];
};

extern "C" DECOMP_NOINLINE void* GetSlotWeapon_867c00(const Player_867c00_hx* self, u32 idx)
{
    s8 slot = self->m_slots1714[idx];
    if (slot == -1 || static_cast<u8>(slot) >= 9)
        return nullptr;
    return EntGetRaw_hx(self->m_hWeapons16B8[slot]);
}

// @decomp va=0x140736b50 size=67 status=cleaned symbol=CreateAndRelease_736b50
struct RefObj_736b50_hx
{
    u8 pad00[0xA8];
    u16 wA8;
    u8 padAA[0x16];
    u32 dC0;
    u8 padC4[0x88];
    u32 d14C;
    s32 refCount150;
};

extern "C" DECOMP_NOINLINE RefObj_736b50_hx* CreateAndRelease_736b50()
{
    void* tmp;
    void** pRet = sub_140736c00(&tmp);
    RefObj_736b50_hx* ret = static_cast<RefObj_736b50_hx*>(*pRet);
    RefObj_736b50_hx* obj = static_cast<RefObj_736b50_hx*>(tmp);
    if (obj && --obj->refCount150 == 0 && (obj->d14C & 2) && obj->wA8 == 0)
        obj->dC0 |= 1;
    return ret;
}
} // namespace ag_u6

// --- Merged from c_client_ops_52.cpp ---
namespace ag_u7 {
// Client entity IMemAlloc container purges, lazy subobject init, and dissolve creation.

namespace
{
struct IMemAlloc_ex
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct EntInfo_ex
{
    void* m_pEntity;
    s32   m_SerialNumber;
    s32   m_pad0C;
    void* m_pPrev;
    void* m_pNext;
};
static_assert(sizeof(EntInfo_ex) == 0x20, "EntInfo size");

struct UtlMem_ex
{
    void* m_pMemory;
    s64   m_nAllocCount;
    s64   m_nGrowSize;

    void Purge(IMemAlloc_ex*& gAlloc, IMemAlloc_ex* (*createFn)())
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc_ex* pAlloc = gAlloc;
                void* pMem = m_pMemory;
                if (!pAlloc)
                {
                    pAlloc = createFn();
                    pMem = m_pMemory;
                    gAlloc = pAlloc;
                }
                pAlloc->Free(pMem);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }
};

extern "C" {
    extern IMemAlloc_ex* g_pMemAlloc_ex;

    void sub_1406b7a60(void* self);
    void sub_1405cf4f0();
    void sub_1405cfb90(void* self);
    void sub_1406b3480(void* self);
    void* sub_1405b88d0(void* self);
    void sub_1405b8940(void* obj, void* owner);
    void sub_1405b89b0(void* obj, void* arg);
    void* sub_1405f0a60(void* self);
    void* sub_140626ba0(void* self);
    void sub_140489ff0(void* self);
    void sub_14083b410(void* self);
    void* sub_140631ae0(void* self);
    void sub_1406207f0(void* ent);
    void sub_14061ae90(void* ent, void* parent, s32 a, s32 b);
    void sub_14061e9a0(void* ent, void* model);
    void sub_140631cc0(void* sub, s32 flag);

    extern void* g_pShadowList_ex;
    extern EntInfo_ex g_EntList_ex[1];
    extern u8 g_vtbl_880cf0_ex;
}

static __forceinline IMemAlloc_ex* EnsureAlloc_ex()
{
    IMemAlloc_ex* p = g_pMemAlloc_ex;
    if (!p)
    {
        p = MemAlloc_CreateAs<IMemAlloc_ex>();
        g_pMemAlloc_ex = p;
    }
    return p;
}

struct Obj_6b3840_ex
{
    UtlMem_ex m_mem;
    u16 m_w18;
    u16 m_w1A;
    u16 m_w1C;
    u16 m_w1E;
    u16 m_w20;
    u16 m_w22;
    void* m_pElements;
};

struct ShadowTree_ex
{
    UtlMem_ex m_mem;
    u16 m_w18;
    u16 m_w1A;
    u16 m_w1C;
    u16 m_w1E;
    u16 m_w20;
    u16 m_w22;
    u32 pad24;
    void* m_pElements;
};

struct ShadowMgr_ex
{
    u8 pad00[0x1D0];
    ShadowTree_ex m_tree;
};

struct IShadowList_ex
{
    void** vtbl;
    void Remove(void* fn)
    {
        using Fn = void (__fastcall*)(IShadowList_ex*, void*);
        reinterpret_cast<Fn>(vtbl[0x280 / 8])(this, fn);
    }
};

struct Ent5ef5b0_ex
{
    void** vtbl;
    u8 pad08[0x3E4];
    u8 m_flags3EC;
    u8 pad3ED[0xC73];
    void* m_pObj1060;
    u8 pad1068[0x2A0];
    u8 m_sub1308;
};

struct Obj_880cf0_ex
{
    void* vtbl;
    u8 pad08[0x28];
    UtlMem_ex m_mem;
};

struct DissolveSrc_ex
{
    void** vtbl;
    u8 pad08[0x90];
    u32 m_flags98;
    u8 pad9C[0x81C];
    u32 m_hDissolve8B8;
};

struct DissolveEnt_ex
{
    void** vtbl;
    u32 m_hSelf08;
    u32 pad0C;
    u64 pad10;
    u8 m_sub18;
    u8 pad19[0x9EF];
    f32 m_flTimeA08;
    f32 m_flA0C;
    f32 m_flA10;
    f32 m_flA14;
    f32 m_flA18;
    f32 m_flA1C;
    f32 m_flA20;
    f32 m_flA24;
    s32 m_nA28;
    u8 padA2C[0x34];
    u8 m_bA60;
};
} // namespace

// @decomp va=0x1406b3840 size=112 status=cleaned symbol=RBTreePurge_6b3840
extern "C" DECOMP_NOINLINE void RBTreePurge_6b3840(Obj_6b3840_ex* self)
{
    sub_1406b7a60(self);
    self->m_mem.Purge(g_pMemAlloc_ex, MemAlloc_CreateAs<IMemAlloc_ex>);
    self->m_w20 = 0;
    self->m_w22 = 0xFFFF;
    self->m_w1C = 0xFFFF;
    self->m_pElements = self->m_mem.m_pMemory;
}

// @decomp va=0x1405cf690 size=158 status=cleaned symbol=CClientShadowMgr_vfunc_3
extern "C" DECOMP_NOINLINE void CClientShadowMgr_vfunc_3(ShadowMgr_ex* self)
{
    if (g_pShadowList_ex)
        static_cast<IShadowList_ex*>(g_pShadowList_ex)->Remove(reinterpret_cast<void*>(&sub_1405cf4f0));
    sub_1405cfb90(self);
    ShadowTree_ex* tree = &self->m_tree;
    sub_1406b3480(tree);
    tree->m_mem.Purge(g_pMemAlloc_ex, MemAlloc_CreateAs<IMemAlloc_ex>);
    tree->m_w20 = 0;
    tree->m_w22 = 0xFFFF;
    tree->m_w1C = 0xFFFF;
    tree->m_pElements = tree->m_mem.m_pMemory;
}

// @decomp va=0x1405ef5b0 size=180 status=cleaned symbol=EnsureSubObj_5ef5b0
extern "C" DECOMP_NOINLINE void EnsureSubObj_5ef5b0(Ent5ef5b0_ex* self)
{
    if (!(self->m_flags3EC & 1))
        return;
    if (!self->m_pObj1060)
    {
        void* mem = EnsureAlloc_ex()->Alloc(0x60);
        void* obj = mem ? sub_1405b88d0(mem) : nullptr;
        self->m_pObj1060 = obj;
        sub_1405b8940(obj, self);
    }
    void* a = sub_1405f0a60(self);
    sub_1405b89b0(self->m_pObj1060, a);
    using CheckFn = bool (__fastcall*)(Ent5ef5b0_ex*);
    if (reinterpret_cast<CheckFn>(self->vtbl[0x148 / 8])(self))
    {
        void* b = sub_140626ba0(self);
        if (b)
            sub_1405b89b0(&self->m_sub1308, b);
    }
}

// @decomp va=0x140880cf0 size=184 status=cleaned symbol=Dtor_880cf0
extern "C" DECOMP_NOINLINE void Dtor_880cf0(Obj_880cf0_ex* self)
{
    sub_140489ff0(&self->m_mem);
    self->m_mem.Purge(g_pMemAlloc_ex, MemAlloc_CreateAs<IMemAlloc_ex>);
    self->m_mem.Purge(g_pMemAlloc_ex, MemAlloc_CreateAs<IMemAlloc_ex>);
    self->vtbl = &g_vtbl_880cf0_ex;
    sub_14083b410(self);
}

// @decomp va=0x14090be80 size=365 status=cleaned symbol=CreateDissolve_90be80
extern "C" DECOMP_NOINLINE DissolveEnt_ex* CreateDissolve_90be80(DissolveSrc_ex* src, f32 duration, bool notify)
{
    void* mem = EnsureAlloc_ex()->Alloc(0xA80);
    memset(mem, 0, 0xA80);
    DissolveEnt_ex* ent = mem ? static_cast<DissolveEnt_ex*>(sub_140631ae0(mem)) : nullptr;
    using InitFn = bool (__fastcall*)(DissolveEnt_ex*, const char*, s32);
    if (!reinterpret_cast<InitFn>(ent->vtbl[0x2E8 / 8])(ent, "sprites/blueglow1.vmt", 0))
    {
        sub_1406207f0(ent);
        return nullptr;
    }
    src->m_flags98 |= 0x1000000;
    sub_14061ae90(ent, src, 0, 0);
    using GetMdlFn = void* (__fastcall*)(DissolveSrc_ex*);
    void* mdl = reinterpret_cast<GetMdlFn>(src->vtbl[0x40 / 8])(src);
    sub_14061e9a0(ent, mdl);
    ent->m_flTimeA08 = duration;
    ent->m_flA0C = 2.0f;
    ent->m_flA10 = 0.0f;
    ent->m_flA14 = 1.9f;
    ent->m_flA18 = 0.1f;
    ent->m_flA1C = 0.0f;
    ent->m_flA20 = 1.0f;
    ent->m_flA24 = 0.0f;
    ent->m_nA28 = 0;
    ent->m_bA60 = 0;
    u32 h = src->m_hDissolve8B8;
    void* cur = nullptr;
    if (h != 0xFFFFFFFFu)
    {
        EntInfo_ex* info = &g_EntList_ex[static_cast<u16>(h)];
        if (info->m_SerialNumber == static_cast<s32>(h >> 16))
            cur = info->m_pEntity;
    }
    if (cur != ent)
        src->m_hDissolve8B8 = ent->m_hSelf08;
    if (notify)
        sub_140631cc0(&ent->m_sub18, 1);
    return ent;
}
} // namespace ag_u7

// --- Merged from c_client_ops_53.cpp ---
namespace ag_u8 {
// Client entity exact helpers: RBTree destructor, pointer list purge, renderable forwarder,
// and CHandle list lookup/removal.

namespace
{
struct IMemAlloc_eb1
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct UtlMem_eb1
{
    void* m_pMemory;
    s64   m_nAllocCount;
    s64   m_nGrowSize;

    void Purge(IMemAlloc_eb1*& gAlloc, IMemAlloc_eb1* (*createFn)())
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc_eb1* pAlloc = gAlloc;
                void* pMem = m_pMemory;
                if (!pAlloc)
                {
                    pAlloc = createFn();
                    pMem = m_pMemory;
                    gAlloc = pAlloc;
                }
                pAlloc->Free(pMem);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }
};

struct EntInfo_eb1
{
    void* m_pEntity;
    s32   m_SerialNumber;
    s32   m_pad0C;
    void* m_pPrev;
    void* m_pNext;
};
static_assert(sizeof(EntInfo_eb1) == 0x20, "EntInfo size");

struct CHandle_eb1
{
    u32 m_Index;
};

extern "C" {
    extern IMemAlloc_eb1* g_pMemAlloc_eb1;
    extern void* g_vtbl_5c4e40_eb1;
    extern struct Iface_eb1* g_pSys_61a420_eb1;
    extern EntInfo_eb1 g_EntList_eb1[1];

    void sub_1406b6f60(void* p);
    void sub_1406b7120(void* p);
}

static __forceinline IMemAlloc_eb1* EnsureAlloc_eb1()
{
    IMemAlloc_eb1* p = g_pMemAlloc_eb1;
    if (!p)
    {
        p = MemAlloc_CreateAs<IMemAlloc_eb1>();
        g_pMemAlloc_eb1 = p;
    }
    return p;
}

static __forceinline void* HandleGet_eb1(CHandle_eb1 h)
{
    if (h.m_Index == 0xFFFFFFFFu)
        return nullptr;
    s32 ser = static_cast<s32>(h.m_Index >> 16);
    if (g_EntList_eb1[static_cast<u16>(h.m_Index)].m_SerialNumber == ser)
        return g_EntList_eb1[static_cast<u16>(h.m_Index)].m_pEntity;
    return nullptr;
}

struct RBTree_5c4e40_eb1
{
    u64 pad00;
    UtlMem_eb1 m_mem;

    ~RBTree_5c4e40_eb1()
    {
        sub_1406b7120(this);
        sub_1406b7120(this);
        m_mem.Purge(g_pMemAlloc_eb1, MemAlloc_CreateAs<IMemAlloc_eb1>);
    }
};

struct Obj_5c4e40_eb1
{
    void* vtbl;
    RBTree_5c4e40_eb1 m_tree;
};

struct Obj_8394a0_eb1
{
    u8 pad00[0x40];
    s64 m_q40;
    u64 pad48;
    void** m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nCount;
};

struct Iface_eb1
{
    void** vtbl;
};

struct Ent_61a420_eb1
{
    u8 pad00[0x10];
    void** m_pRenderableVtbl;
    u8 pad18[0x30];
    void* m_p48;
    u8 pad50[0x919];
    u8 m_b969;
};

struct HandleVec_7095b0_eb1
{
    CHandle_eb1* m_pMemory;
    u8 pad08[0x10];
    s32 m_nCount;
};

struct ListEntry_889dc0_eb1
{
    CHandle_eb1 m_hEnt;
    s32 m_nTag;
};

struct List_889dc0_eb1
{
    u32 pad00;
    ListEntry_889dc0_eb1 m_entries[16];
    s32 m_nCount;
};

struct Ent_889dc0_eb1
{
    u8 pad00[0x9C8];
    List_889dc0_eb1* m_pList;
};
} // namespace

// @decomp va=0x1405c4e40 size=131 status=cleaned symbol=Dtor_5c4e40
extern "C" DECOMP_NOINLINE void Dtor_5c4e40(Obj_5c4e40_eb1* self)
{
    sub_1406b6f60(&self->m_tree);
    self->m_tree.~RBTree_5c4e40_eb1();
    self->vtbl = &g_vtbl_5c4e40_eb1;
}

// @decomp va=0x1408394a0 size=176 status=cleaned symbol=PurgePtrList_8394a0
extern "C" DECOMP_NOINLINE void PurgePtrList_8394a0(Obj_8394a0_eb1* self)
{
    for (s32 i = 0; i < self->m_nCount; ++i)
    {
        IMemAlloc_eb1* a = EnsureAlloc_eb1();
        void* elem = *reinterpret_cast<void**>(reinterpret_cast<u8*>(self->m_pMemory) + i * 8);
        a->Free(elem);
    }
    self->m_nCount = 0;
    if (self->m_nGrowSize >= 0)
    {
        if (self->m_pMemory)
        {
            IMemAlloc_eb1* pAlloc = g_pMemAlloc_eb1;
            void* pMem = self->m_pMemory;
            if (!pAlloc)
            {
                pAlloc = MemAlloc_CreateAs<IMemAlloc_eb1>();
                pMem = self->m_pMemory;
                g_pMemAlloc_eb1 = pAlloc;
            }
            pAlloc->Free(pMem);
            self->m_pMemory = nullptr;
        }
        self->m_nAllocCount = 0;
    }
    self->m_q40 = 0;
}

// @decomp va=0x14061a420 size=173 status=cleaned symbol=ForwardRenderable_61a420
extern "C" DECOMP_NOINLINE s32 ForwardRenderable_61a420(Ent_61a420_eb1* self, s32 arg)
{
    if (self->m_b969)
        return 2;
    void** mv = g_pSys_61a420_eb1->vtbl;
    using GetIntFn = s32 (__fastcall*)(void*);
    using GetU16Fn = u16 (__fastcall*)(void*);
    using DispatchFn = s32 (__fastcall*)(Iface_eb1*, void*, s32, u16, s32, s32);
    void* rend = &self->m_pRenderableVtbl;
    s32 x = reinterpret_cast<GetIntFn>(self->m_pRenderableVtbl[0x68 / 8])(rend);
    u16 y = reinterpret_cast<GetU16Fn>(self->m_pRenderableVtbl[0xF0 / 8])(rend);
    s32 z = reinterpret_cast<GetIntFn>(self->m_pRenderableVtbl[0xE8 / 8])(rend);
    Iface_eb1* sys = g_pSys_61a420_eb1;
    return reinterpret_cast<DispatchFn>(mv[0x98 / 8])(sys, self->m_p48, z, y, x, arg);
}

// @decomp va=0x1407095b0 size=156 status=cleaned symbol=FindHandle_7095b0
extern "C" DECOMP_NOINLINE s32 FindHandle_7095b0(HandleVec_7095b0_eb1* self, CHandle_eb1* pTarget)
{
    for (s32 i = 0; i < self->m_nCount; ++i)
    {
        void* target = HandleGet_eb1(*pTarget);
        void* cur = HandleGet_eb1(self->m_pMemory[i]);
        if (cur == target)
            return i;
    }
    return -1;
}

// @decomp va=0x140889dc0 size=191 status=cleaned symbol=RemoveListEntry_889dc0
extern "C" DECOMP_NOINLINE void RemoveListEntry_889dc0(Ent_889dc0_eb1* self, void* target, s32 tag)
{
    List_889dc0_eb1* list = self->m_pList;
    if (!list)
        return;
    s32 i = 0;
    for (; i < list->m_nCount; ++i)
    {
        if (list->m_entries[i].m_nTag == tag && HandleGet_eb1(list->m_entries[i].m_hEnt) == target)
            break;
    }
    --list->m_nCount;
    list->m_entries[i] = list->m_entries[list->m_nCount];
    list->m_entries[list->m_nCount].m_hEnt.m_Index = 0xFFFFFFFFu;
    if (list->m_nCount == 0)
        self->m_pList = nullptr;
}
} // namespace ag_u8

// --- Merged from c_client_ops_54.cpp ---
namespace ag_u9 {
// Client entity exact-matched zero-call leaf helpers.

namespace
{
struct UserCmd_le
{
    s32 m_nCommandNumber;
    u8 pad04[0x27C];
};
static_assert(sizeof(UserCmd_le) == 0x280, "UserCmd size");

struct PerUser_7054b0_le
{
    u8 pad00[0xF8];
    UserCmd_le* m_pCmds;
    u8 pad100[0xD30];
};
static_assert(sizeof(PerUser_7054b0_le) == 0xE30, "PerUser size");

struct Pair_71b5e0_le
{
    s32 m_nVal;
    s32 m_nKey;
};

struct PairStore_71b5e0_le
{
    s32 pad00[2];
    s32 m_nCount;
    Pair_71b5e0_le m_arr[64];
};

struct Player_8056d0_le
{
    u8 pad00[0x2240];
    u8* m_pData2240;
};

struct Move_8056d0_le
{
    u8 pad00[0x08];
    Player_8056d0_le* m_pPlayer;
};

extern "C" {
    extern PairStore_71b5e0_le g_Pairs_71b5e0_le;
    extern u32 g_nDuckA_8056d0_le;
    extern u32 g_nDuckB_8056d0_le;
    extern u32 g_nStandA_8056d0_le;
    extern u32 g_nStandB_8056d0_le;
}
} // namespace

// @decomp va=0x1407054b0 size=78 status=cleaned symbol=CInput_GetUserCmd
extern "C" DECOMP_NOINLINE UserCmd_le* CInput_GetUserCmd(PerUser_7054b0_le* self, s32 slot, s32 seq)
{
    PerUser_7054b0_le* user = (slot == -1) ? self : &self[slot];
    UserCmd_le* cmd = &user->m_pCmds[seq % 750];
    if (cmd->m_nCommandNumber != seq)
        return nullptr;
    return cmd;
}

// @decomp va=0x14071b5e0 size=99 status=cleaned symbol=UpdateMaxPair_71b5e0
extern "C" DECOMP_NOINLINE void UpdateMaxPair_71b5e0(s32* pKey, s32 val)
{
    for (s32 i = 0; i < g_Pairs_71b5e0_le.m_nCount; ++i)
    {
        if (g_Pairs_71b5e0_le.m_arr[i].m_nKey == *pKey)
        {
            g_Pairs_71b5e0_le.m_arr[i].m_nVal = (g_Pairs_71b5e0_le.m_arr[i].m_nVal > val) ? g_Pairs_71b5e0_le.m_arr[i].m_nVal : val;
            return;
        }
    }
    g_Pairs_71b5e0_le.m_arr[g_Pairs_71b5e0_le.m_nCount].m_nKey = *pKey;
    g_Pairs_71b5e0_le.m_arr[g_Pairs_71b5e0_le.m_nCount].m_nVal = val;
    ++g_Pairs_71b5e0_le.m_nCount;
}

// @decomp va=0x1408056d0 size=53 status=cleaned symbol=GetPlayerViewOffset_8056d0
extern "C" DECOMP_NOINLINE void* GetPlayerViewOffset_8056d0(Move_8056d0_le* self, bool ducked)
{
    u8* d = self->m_pPlayer->m_pData2240;
    return ducked ? (d + g_nDuckA_8056d0_le + g_nDuckB_8056d0_le) : (d + g_nStandA_8056d0_le + g_nStandB_8056d0_le);
}
} // namespace ag_u9

// --- Merged from c_client_ops_55.cpp ---
namespace ag_u10 {
// Client ref-counted object factory helper.

namespace
{
struct IMemAlloc_ro
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
};

struct RefObj_ro
{
    void** vtbl;
    u8 pad08[0x144];
    u32 m_nFlags14C;
    s32 m_nRefCount;
    u32 pad154;
    f32 m_fl158;
    f32 m_fl15C;
    s32 m_n160;
};

struct SmartPtr_ro
{
    RefObj_ro* m_p;
};

extern "C" {
    extern IMemAlloc_ro* g_pMemAlloc_ro;
    void sub_140736a10(void* p);
    extern void* g_vt_736_ro;
}
} // namespace

// @decomp va=0x140736c00 size=154 status=cleaned symbol=CreateRefObj_736c00
extern "C" DECOMP_NOINLINE SmartPtr_ro* CreateRefObj_736c00(SmartPtr_ro* out)
{
    if (!g_pMemAlloc_ro)
        g_pMemAlloc_ro = MemAlloc_CreateAs<IMemAlloc_ro>();
    RefObj_ro* p = static_cast<RefObj_ro*>(g_pMemAlloc_ro->Alloc(0x168));
    if (p)
    {
        sub_140736a10(p);
        p->vtbl = &g_vt_736_ro;
        p->m_fl158 = 16.0f;
        p->m_fl15C = 64.0f;
        p->m_n160 = -1;
    }
    else
    {
        p = nullptr;
    }
    p->m_nFlags14C |= 2u;
    out->m_p = nullptr;
    RefObj_ro* keep = reinterpret_cast<RefObj_ro*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(p))));
    if (keep)
    {
        ++keep->m_nRefCount;
        out->m_p = keep;
    }
    return out;
}
} // namespace ag_u10

// --- Merged from c_client_ops_56.cpp ---
namespace ag_u11 {
// Client entity CUtlLinkedList RemoveAll helpers and container purges.

namespace
{
struct IMemAlloc_rm
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct Node_10_08_rm { u8 pad[0x08]; u16 m_Prev; u16 m_Next; u32 pad0C; };
struct Node_0A_06_rm { u8 pad[0x06]; u16 m_Prev; u16 m_Next; };
using ClientLists::Node_10_0C_rm;
struct Node_140_130_rm { u8 pad[0x130]; u16 m_Prev; u16 m_Next; u8 pad134[0x0C]; };
struct Node_18_10_rm { u8 pad[0x10]; u16 m_Prev; u16 m_Next; u32 pad14; };
struct Node_64_60_rm { u8 pad[0x60]; u16 m_Prev; u16 m_Next; };

using ClientLists::UtlList_rm;

struct GlobalList_709c60_rm
{
    Node_18_10_rm* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    u16 m_Head;
    u16 m_Tail;
    u16 m_FirstFree;
    u16 m_Count;
    u16 m_w20;
    u16 m_w22;
};

struct List_5ebf70_rm
{
    Node_64_60_rm* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    u16 m_Head;
    u16 m_Tail;
    u16 m_FirstFree;
    u16 m_Count;
    u16 m_w20;
    u16 m_w22;
};

extern "C" {
    extern GlobalList_709c60_rm g_List709c60_rm;
    extern IMemAlloc_rm* g_pMemAlloc_rm;
    void sub_14117fcf0(void* p, size_t sz);
}
} // namespace

// @decomp va=0x1406b3190 size=117 status=cleaned symbol=UtlList_RemoveAll_6b3190
extern "C" DECOMP_NOINLINE void UtlList_RemoveAll_6b3190(UtlList_rm<Node_10_08_rm>* self)
{
    self->RemoveAll();
}

// @decomp va=0x1406b7a60 size=117 status=cleaned symbol=UtlList_RemoveAll_6b7a60
extern "C" DECOMP_NOINLINE void UtlList_RemoveAll_6b7a60(UtlList_rm<Node_0A_06_rm>* self)
{
    self->RemoveAll();
}

// @decomp va=0x14090d340 size=117 status=cleaned symbol=UtlList_RemoveAll_90d340
extern "C" DECOMP_NOINLINE void UtlList_RemoveAll_90d340(UtlList_rm<Node_10_0C_rm>* self)
{
    self->RemoveAll();
}

// @decomp va=0x1406b3480 size=130 status=cleaned symbol=UtlList_RemoveAll_6b3480
extern "C" DECOMP_NOINLINE void UtlList_RemoveAll_6b3480(UtlList_rm<Node_140_130_rm>* self)
{
    self->RemoveAll();
}

// @decomp va=0x140709c60 size=136 status=cleaned symbol=UtlList_RemoveAll_709c60
extern "C" DECOMP_NOINLINE void UtlList_RemoveAll_709c60()
{
    if (g_List709c60_rm.m_w22 != 0xFFFFu)
    {
        u16 i = g_List709c60_rm.m_Head;
        if (i != 0xFFFFu)
        {
            do
            {
                u16 next = g_List709c60_rm.m_pMemory[i].m_Next;
                Node_18_10_rm& elem = g_List709c60_rm.m_pMemory[i];
                elem.m_Prev = i;
                elem.m_Next = (next == 0xFFFFu) ? g_List709c60_rm.m_FirstFree : next;
                i = next;
            } while (i != 0xFFFFu);
            g_List709c60_rm.m_FirstFree = (g_List709c60_rm.m_Head != 0xFFFFu) ? g_List709c60_rm.m_Head : g_List709c60_rm.m_FirstFree;
        }
        g_List709c60_rm.m_Head = 0xFFFFu;
        g_List709c60_rm.m_Tail = 0xFFFFu;
        g_List709c60_rm.m_Count = 0;
    }
}

// @decomp va=0x1405ebf70 size=211 status=cleaned symbol=DestroyList_5ebf70
extern "C" DECOMP_NOINLINE void* DestroyList_5ebf70(UtlList_rm<Node_64_60_rm>* self)
{
    self->RemoveAll();
    if (self->m_nGrowSize >= 0)
    {
        if (self->m_pMemory)
        {
            IMemAlloc_rm* pAlloc = g_pMemAlloc_rm;
            void* pMem = self->m_pMemory;
            if (!pAlloc)
            {
                pAlloc = MemAlloc_CreateAs<IMemAlloc_rm>();
                pMem = self->m_pMemory;
                g_pMemAlloc_rm = pAlloc;
            }
            pAlloc->Free(pMem);
            self->m_pMemory = nullptr;
        }
        self->m_nAllocCount = 0;
    }
    sub_14117fcf0(self, 0x30);
    return self;
}
} // namespace ag_u11

// --- Merged from c_client_ops_57.cpp ---
namespace ag_u12 {
// Client CUtlVector block insertion helper (80-byte elements).

namespace
{
struct IMemAlloc_vb
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" {
    extern IMemAlloc_vb* g_pMemAlloc_vb;
}

static __forceinline IMemAlloc_vb* MemAlloc_vb()
{
    if (!g_pMemAlloc_vb)
        g_pMemAlloc_vb = MemAlloc_CreateAs<IMemAlloc_vb>();
    return g_pMemAlloc_vb;
}

template <size_t ElemSize>
struct UtlStorage_vb
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    static __forceinline s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    __forceinline void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)MemAlloc_vb()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)MemAlloc_vb()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct UtlVector_vb
{
    UtlStorage_vb<ElemSize> m_Memory;
    s32 m_Size;

    __forceinline void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

    __forceinline void Shift(s32 index, s32 n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n) * ElemSize, m_Memory.m_pMemory + index * ElemSize, remaining * ElemSize);
    }
};
} // namespace

// @decomp va=0x1406ba050 size=378 status=cleaned symbol=Vector_InsertBlock80_6ba050
extern "C" DECOMP_NOINLINE s32 Vector_InsertBlock80_6ba050(UtlVector_vb<80>* __restrict self, s32 index, s32 n)
{
    if (!n)
        return index;
    self->Shift(index, n);
    return index;
}
} // namespace ag_u12

// --- Merged from c_client_ops_58.cpp ---
namespace ag_u13 {
// Client vector-copy dispatch thunk.

namespace
{
struct Vector_wr
{
    f32 x, y, z;
};

extern "C" void sub_1408ed2e0(void* a, void* b, void* c, const Vector_wr* v);
} // namespace

// @decomp va=0x1408b3500 size=48 status=cleaned symbol=Wrapper_8b3500
extern "C" DECOMP_NOINLINE void* Wrapper_8b3500(void* a, void* b, void* c)
{
    Vector_wr tmp;
    Vector_wr copy = tmp;
    sub_1408ed2e0(a, b, c, &copy);
    return a;
}
} // namespace ag_u13

// --- Merged from c_client_ops_59.cpp ---
namespace ag_u14 {
// Client entity exact-matched netvar and emitter constructor helpers (wave 6H).

namespace
{
struct NetVarEntry
{
    u8 pad00[0x0C];
    s32 m_nType;
    s32 m_nOffset;
    u8 pad14[0x24];
};
static_assert(sizeof(NetVarEntry) == 0x38, "NetVarEntry stride");

struct EntInfo
{
    u8* m_pEntity;
    s32 m_nSerial;
    u8 pad0C[0x14];
};

extern "C" {
    bool sub_14088adf0(const char* name, s32* outIdx);
    void sub_1408ddb70(const char* fmt, ...);
    extern NetVarEntry g_NetVars_88b[];
    extern void* g_pNetVarMgr_88b;
    extern EntInfo g_EntList_88b[];

    extern void* g_vt_CSimpleEmitter;
    void sub_14072c850(void* p);
    void* sub_14072c760();
    void sub_14072f250(void* mgr, void* sub, void* self);
}

template <class T>
static __forceinline T& FieldRef(void* p, size_t off)
{
    return *reinterpret_cast<T*>(static_cast<u8*>(p) + off);
}
} // namespace

// @decomp va=0x14088b040 size=164 status=cleaned symbol=GetNetVarEntity_88b040
extern "C" DECOMP_NOINLINE u8* GetNetVarEntity_88b040(const char* name)
{
    s32 idx;
    if (!sub_14088adf0(name, &idx))
        return nullptr;
    u8* res = nullptr;
    if (g_NetVars_88b[idx].m_nType != 7)
    {
        sub_1408ddb70("Network var \"%s\" is not an entity", name);
    }
    else
    {
        using GetHandleFn = u32* (__fastcall*)(void*, s32*, s32);
        u32* ph = (*reinterpret_cast<GetHandleFn**>(g_pNetVarMgr_88b))[0x768 / 8](
            g_pNetVarMgr_88b, &idx, g_NetVars_88b[idx].m_nOffset);
        if (*ph != 0xFFFFFFFFu)
        {
            EntInfo* info = &g_EntList_88b[*ph & 0xFFFFu];
            if (info->m_nSerial == static_cast<s32>(*ph >> 16))
                res = info->m_pEntity;
        }
    }
    return res;
}

// @decomp va=0x140736a10 size=103 status=cleaned symbol=CSimpleEmitter_ctor
extern "C" DECOMP_NOINLINE u8* CSimpleEmitter_ctor(u8* self)
{
    FieldRef<void*>(self, 0) = &g_vt_CSimpleEmitter;
    sub_14072c850(self + 0x10);
    FieldRef<const char*>(self, 0x08) = "CSimpleEmitter";
    _ReadWriteBarrier();
    FieldRef<u64>(self, 0x140) = 0;
    FieldRef<u32>(self, 0x148) = 0;
    _ReadWriteBarrier();
    FieldRef<u64>(self, 0x14C) = 2;
    sub_14072f250(sub_14072c760(), self + 0x10, self);
    return self;
}
} // namespace ag_u14

// --- Merged from c_client_ops_6.cpp ---
namespace ag_u15 {
// Client map-entity lump parser.

namespace ClientMapEntityParse
{
struct CMapEntityParser
{
    const char* m_pCursor;     // +0x00
    u8 m_pad08[0x08];
    void* m_pResult;           // +0x10
};

struct IEntFactoryVtbl
{
    u8 m_pad00[0x10];
    void (*Destroy)(void* self);
};

struct CCreatedEnt
{
    u8 m_pad00[0x18];
    IEntFactoryVtbl* m_pVtbl;  // +0x18
};

extern "C" const char* ParseToken_14083B530(const char* src, char* token);
extern "C" char* strncpy(char* dst, const char* src, size_t n);
extern "C" void Warning_140464C60(const char* fmt, ...);
extern "C" CCreatedEnt* CreateMapEntity_1407388A0();
extern "C" void LoadEntityKeyValues_1407D57A0(CCreatedEnt* ent, CMapEntityParser* parser);
extern "C" bool DispatchSpawn_140738D30(CCreatedEnt* ent);
} // namespace ClientMapEntityParse

using namespace ClientMapEntityParse;

// @decomp va=0x1407399f0 symbol=ParseMapEntity_1407399F0 status=cleaned name=ParseMapEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void* ParseMapEntity_1407399F0(CMapEntityParser* parser)
{
    char key[2048];
    char className[2048];
    const char* cursor = parser->m_pCursor;
    bool foundClass = false;

    while (cursor != nullptr)
    {
        key[0] = '\0';
        cursor = ParseToken_14083B530(cursor, key);
        if (key[0] == '}')
            break;

        bool isClass = (strcmp(key, "classname") == 0);
        key[0] = '\0';
        if (isClass)
        {
            if (cursor)
                ParseToken_14083B530(cursor, key);
            strncpy(className, key, 2048);
            className[2047] = '\0';
            foundClass = true;
            break;
        }
        if (!cursor)
            break;
        cursor = ParseToken_14083B530(cursor, key);
    }

    if (!foundClass)
        Warning_140464C60("classname missing from entity!\n");

    CCreatedEnt* ent = CreateMapEntity_1407388A0();
    if (ent)
    {
        LoadEntityKeyValues_1407D57A0(ent, parser);
        if (!DispatchSpawn_140738D30(ent))
            ent->m_pVtbl->Destroy(&ent->m_pVtbl);
    }
    return parser->m_pResult;
}
} // namespace ag_u15

// --- Merged from c_client_ops_60.cpp ---
namespace ag_u16 {
// Client entity exact-matched validation and notification helpers (wave 6H).

namespace
{
struct Range
{
    u16 pad00;
    u16 start;
    u16 count;
};

struct Item16
{
    u16 typeIdx;
    u16 flags;
    u16 off;
    u8 pad06[0x0A];
};

struct SysVtbl_702
{
    void* pad[0x220 / 8];
    void (*Call)(void*, s32, s32, s32);
};

struct SysObj_702
{
    SysVtbl_702* vtbl;
};

extern "C" {
    void sub_1408ddb70(const char* fmt, ...);
    extern SysObj_702 g_SysObj_702;

    extern u8 g_TypeTable_8e9[];
    extern void* g_pSys_8e9;
}
} // namespace

// @decomp va=0x140702b90 size=157 status=cleaned symbol=ValidatePow2AndCall_702b90
extern "C" DECOMP_NOINLINE void ValidatePow2AndCall_702b90(s32 a, s32 b, s32 c)
{
    s32 vals[3] = { a, b, c };
    for (s32 i = 0; i < 3; ++i)
    {
        bool ok = false;
        for (s32 bit = 0; bit < 32; ++bit)
        {
            if (vals[i] == (1 << bit))
            {
                ok = true;
                break;
            }
        }
        if (!ok && vals[i] != -1)
            sub_1408ddb70("Button code not found when linking on parameter %i\n", i);
    }
    g_SysObj_702.vtbl->Call(&g_SysObj_702, a, b, c);
}

// @decomp va=0x1408e9f90 size=160 status=cleaned symbol=NotifyType7_8e9f90
extern "C" DECOMP_NOINLINE void NotifyType7_8e9f90(u8* self, Range* range)
{
    for (u64 i = 0; i < range->count; ++i)
    {
        Item16* it = reinterpret_cast<Item16*>(self + 0x2538 + static_cast<size_t>(range->start + i) * 0x10);
        if (it->flags != 0 && g_TypeTable_8e9[static_cast<size_t>(it->typeIdx) * 0x20] == 7 && it->off != 0)
        {
            using Fn = void (*)(void*, void*);
            reinterpret_cast<Fn>((*reinterpret_cast<void***>(g_pSys_8e9))[0x10 / 8])(g_pSys_8e9, self + 0x6E4 + it->off);
        }
    }
}
} // namespace ag_u16

// --- Merged from c_client_ops_61.cpp ---
namespace ag_u17 {
// Client entity exact-matched message dispatch and entity constructor helpers (wave 6H).

namespace
{
extern "C" {
    void* sub_1406928a0(void* self);
    extern void* g_vt_696_0;
    extern void* g_vt_696_10;
    extern void* g_vt_696_18;
    extern void* g_vt_696_20;
    extern void* g_vt_696_28;
}

template <class T>
static __forceinline T& FieldRef(void* p, size_t off)
{
    return *reinterpret_cast<T*>(static_cast<u8*>(p) + off);
}
} // namespace

// @decomp va=0x14074eba0 size=107 status=cleaned symbol=CMessageChars_vfunc_3
extern "C" DECOMP_NOINLINE void CMessageChars_vfunc_3(
    void* self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    using Fn = void (*)(void*, f32, ...);
    reinterpret_cast<Fn>((*reinterpret_cast<void***>(self))[0x28 / 8])(
        self, 0.0f, a1, a2, a3, a4, a5, a6, a7, a8, fmt, args);
    va_end(args);
}

// @decomp va=0x1406961d0 size=96 status=cleaned symbol=InitEnt_6961d0
extern "C" DECOMP_NOINLINE u8* InitEnt_6961d0(u8* self)
{
    sub_1406928a0(self);
    FieldRef<u32>(self, 0x13D0) = 4;
    FieldRef<void*>(self, 0x00) = &g_vt_696_0;
    FieldRef<void*>(self, 0x10) = &g_vt_696_10;
    FieldRef<void*>(self, 0x18) = &g_vt_696_18;
    FieldRef<void*>(self, 0x20) = &g_vt_696_20;
    FieldRef<void*>(self, 0x28) = &g_vt_696_28;
    FieldRef<u32>(self, 0x13C8) = 0;
    FieldRef<u32>(self, 0x13CC) = 0;
    return self;
}
} // namespace ag_u17

// --- Merged from c_client_ops_62.cpp ---
namespace ag_u18 {
// Exact small client entity helpers (wave 6H, batch 5).

namespace
{
struct EntFlagEntry
{
    u8* m_pEntity;
    u64 m_nFlags;
};

extern "C" {
    extern s32 g_nCallPairCount_5fb;
    extern EntFlagEntry* g_pCallPairItems_5fb;
}
} // namespace

// @decomp va=0x1405fbd10 size=96 status=cleaned symbol=CallPair_5fbd10
extern "C" DECOMP_NOINLINE void CallPair_5fbd10(s32 start)
{
    s32 end = (start + 2 < g_nCallPairCount_5fb) ? (start + 2) : g_nCallPairCount_5fb;
    for (s32 i = start; i < end; ++i)
    {
        if (g_pCallPairItems_5fb[i].m_nFlags & 1)
        {
            u8* ent = g_pCallPairItems_5fb[i].m_pEntity;
            using Fn = void (*)(void*);
            reinterpret_cast<Fn>((*reinterpret_cast<void***>(ent))[0x7A8 / 8])(ent);
        }
    }
}
} // namespace ag_u18

// --- Merged from c_client_ops_63.cpp ---
namespace ag_u19 {
// Exact client entity helpers (wave 6H, batch 6).

namespace
{
struct EntInfo_e6 { u8* m_pEntity; s32 m_nSerial; u8 pad0C[0x14]; };

extern "C" {
    extern EntInfo_e6 g_EntList_e6[];
    bool sub_1407ce580(void* ctx, void* ent);

    void* sub_1401b5a00();
    int sub_1411abf48(u64 opts, char* buf, size_t count, const char* fmt, void* locale, va_list ap);

    void sub_14119ffd0(void* dst, s32 val, size_t len);
}

template <class T> static __forceinline T& F_e6(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<u8*>(p) + off); }

static __forceinline u8* ResolveH_e6(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntInfo_e6* info = &g_EntList_e6[h & 0xFFFFu];
    if (info->m_nSerial == static_cast<s32>(h >> 16))
        return info->m_pEntity;
    return nullptr;
}
} // namespace

// @decomp va=0x140867ba0 size=93 status=cleaned symbol=GetValidHandle_867ba0
extern "C" DECOMP_NOINLINE u8* GetValidHandle_867ba0(u8* self, u32 idx)
{
    u8* ent = ResolveH_e6(F_e6<u32>(self, 0x1704 + static_cast<u64>(idx) * 4));
    if (!sub_1407ce580(self + 0x16B0, ent))
        return nullptr;
    return ent;
}

// @decomp va=0x14074ea10 size=224 status=cleaned symbol=CMessageChars_vfunc_5
extern "C" DECOMP_NOINLINE s32 CMessageChars_vfunc_5(
    u8* self, f32 dur, s32 x, s32 y, s32 r, s32 g, s32 b, s32 a, s32 font, s32 mode, const char* fmt, ...)
{
    char buf[1024];
    va_list args;
    va_start(args, fmt);
    u64* opts = static_cast<u64*>(sub_1401b5a00());
    sub_1411abf48(*opts | 1, buf, sizeof(buf), fmt, nullptr, args);
    va_end(args);
    buf[sizeof(buf) - 1] = '\0';

    void* panel = F_e6<void*>(self, 8);
    if (!panel)
        return y;
    using Fn = s32 (*)(void*, f32, ...);
    return reinterpret_cast<Fn>((*reinterpret_cast<void***>(panel))[0x778 / 8])(
        panel, dur, x, y, r, g, b, a, font, mode, buf);
}

// @decomp va=0x140806050 size=67 status=cleaned symbol=C_GameMovement_LevelInit
extern "C" DECOMP_NOINLINE void C_GameMovement_LevelInit(u8* self)
{
    self[0x620] = 0;
    F_e6<void*>(self, 0x08) = nullptr;
    sub_14119ffd0(self + 0x64, 0, 0x408);
    F_e6<u32>(self, 0x470) = 0;
    F_e6<u32>(self, 0x474) = 0;
    F_e6<u32>(self, 0x46C) = 0;
}
} // namespace ag_u19

namespace ag_u3
{
struct CWrapProxy : CMatProxyBase
{
    ProxyInputParam minimum, maximum;
};

// @decomp va=0x140709160 symbol=CWrapProxy_OnBind_140709160 status=cleaned name=CWrapProxy_OnBind subsys=client_entities
extern "C" DECOMP_NOINLINE void CWrapProxy_OnBind_140709160(CWrapProxy* self)
{
    float low = Proxy_GetFloatParam_1406e76a0(&self->minimum);
    float high = Proxy_GetFloatParam_1406e76a0(&self->maximum);
    if (low >= high)
    {
        Proxy_SetFloat_1406e7a50(self, Proxy_GetFloatParam_1406e76a0(&self->minimum));
        return;
    }
    float v[4];
    ReadMatVarVec4(self->m_pResult, self->m_nSrc1Idx, self->m_nSrc1Type, v);
    for (int i = 0; i < 4; ++i)
        v[i] = fmodf(v[i] - low, high - low) + low;
    if (self->m_nComponent >= 0)
        Proxy_SetFloat_1406e7a50(self, v[0]);
    else
        Proxy_SetVec4_1406e7c30(self, v[0], v[1], v[2], v[3]);
}
}
