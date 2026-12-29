// Client entity NetVar accessors, resource helpers, and entity utility twins.
#include "tier0/platform.h"

namespace AgW6lEntityTwins
{

struct NetVarDesc
{
    void* ptr00;
    s32 kind08;
    s32 type0C;
    s32 arg10;
    u8 pad14[0x38 - 0x14];
};
static_assert(sizeof(NetVarDesc) == 0x38, "NetVarDesc size");

struct NetEntVtbl
{
    u8 pad[0x748];
    bool (*GetBool)(void*, s32);
    u16 (*GetU16)(void*, s32);
    s32 (*GetI32)(void*, s32);
};
struct NetEnt { NetEntVtbl* vtbl; };

struct AISettingEntry
{
    u8 pad00[0x1ac0];
    void* kv;
};
static_assert(sizeof(AISettingEntry) == 0x1ac8, "AISettingEntry size");

struct EntAISet
{
    u8 pad00[0x38];
    s32 netIndex;
    u8 pad3c[0x1a34 - 0x3c];
    s32 index1A34;
};

struct AudioMgrVtbl
{
    void (*Restore)(void*, s32);
    s32 (*Save)(void*);
    void* pad10;
    void (*Flush)(void*, s32, s32);
};
struct AudioMgr { AudioMgrVtbl* vtbl; };

struct PoolVtbl
{
    u8 pad00[0x08];
    void (*FreeChunk)(void*, void*);
};

struct ChunkHdr
{
    ChunkHdr* next;
    u32 pad08;
    u32 used;
    u8 data[1];
};

struct ChunkQueue
{
    PoolVtbl* pool;
    u32 pad08;
    u32 head;
    ChunkHdr* cur;
};

struct NetworkCategory
{
    s32 limit[5];
    s32 used[5];
    u8 pad[524 - 40];
};
static_assert(sizeof(NetworkCategory) == 524, "NetworkCategory size");

struct Obj937Vtbl
{
    u8 pad00[0x140];
    bool (*Check140)(void*);
    u8 pad148[0xe8];
    void (*Fn230)(void*);
    u8 pad238[0x6a8];
    s32 (*Check8E0)(void*);
};

struct Sub937Vtbl
{
    u8 pad00[0x08];
    void (*Release)(void*, s32);
};
struct Sub937 { Sub937Vtbl* vtbl; };

struct Obj937
{
    Obj937Vtbl* vtbl;
    u8 pad08[0x150 - 0x08];
    Sub937* subs[2];
};

struct ClientObj6928
{
    void* vtbl00;
    u8 pad08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad30[0x1302 - 0x30];
    u16 val1302;
    u32 val1304;
    u8 pad1308[0x1320 - 0x1308];
    u32 val1320;
};

struct UI92C
{
    struct
    {
        u8 p[0x130];
        s32 (*Find)(void*, const char*);
        u8 p2[0x140 - 0x138];
        void (*Load)(void*, s32, const char*, s32, bool);
        u8 p3[0x1a0 - 0x148];
        s32 (*Alloc)(void*, s32);
    }* vtbl;
};

struct EntHandleEntry
{
    u8* ptr;
    u32 serial;
    u8 pad0C[0x14];
};
static_assert(sizeof(EntHandleEntry) == 0x20, "EntHandleEntry size");

extern "C"
{
    extern NetVarDesc g_NetVars_1685a01a0[];
    NetEnt* LookupNetEnt_14088B0F0(void*, NetVarDesc*);

    extern u8* g_pPlayerTable_16570c5c0;

    extern AISettingEntry* g_pAISettings_16570c5c0;
    const char* GetEntName_1407DC230(EntAISet*);
    void Error_1408DDB70(const char*, ...);
    void* FindKey_1404744E0(void*, const char*, bool);
    void ParseKV_140C47290(void*, u32*);

    extern AudioMgr* g_pAudioMgr_14d415020;
    extern u8 g_bPredicting_1423312e8;
    extern u8 g_bPredFlag_1423312f8;
    void SetSound_1409A7570(void*, const char*);

    extern NetworkCategory g_Categories_1685ae020[];
    extern const char* g_CatNames_14131a440[];

    void BaseInit_14062B7E0(void*);
    extern void* g_Vtbl0_1413cfa50;
    extern void* g_Vtbl10_1413d2948;
    extern void* g_Vtbl18_1413e7718;
    extern void* g_Vtbl20_1413d0488;
    extern void* g_Vtbl28_1413d1f20;

    extern UI92C* g_pUI92C_14d40b3b0;

    extern u32 g_GlobalHandles_14172e9cc[];
    extern EntHandleEntry g_EntList_141f33f58[];
}

} // namespace AgW6lEntityTwins

using namespace AgW6lEntityTwins;

extern "C" {

// @decomp va=0x14088b460 symbol=NetVar_GetInt_14088B460 status=cleaned name=sub_14088b460 subsys=client_entities
DECOMP_NOINLINE bool NetVar_GetInt_14088B460(void* ctx, s32 idx, s32* out)
{
    NetVarDesc* desc = &g_NetVars_1685a01a0[idx];
    if (!desc->ptr00 || static_cast<u32>(desc->kind08) >= 5u)
        return false;
    NetEnt* ent = LookupNetEnt_14088B0F0(ctx, desc);
    if (!ent)
        return false;
    switch (desc->type0C)
    {
    case 0:
        *out = ent->vtbl->GetBool(ent, desc->arg10) ? 1 : 0;
        return true;
    case 1:
    {
        u32 v = ent->vtbl->GetU16(ent, desc->arg10);
        *out = v;
        if (v < 0x200u)
            break;
        *out = static_cast<s32>(v - 0x400u);
        return true;
    }
    case 2:
        *out = ent->vtbl->GetU16(ent, desc->arg10);
        return true;
    case 3:
        *out = ent->vtbl->GetI32(ent, desc->arg10);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        return false;
    default:
        break;
    }
    return true;
}

// @decomp va=0x14088b590 symbol=NetVar_GetBool_14088B590 status=cleaned name=sub_14088b590 subsys=client_entities
DECOMP_NOINLINE bool NetVar_GetBool_14088B590(void* ctx, s32 idx, bool* out)
{
    NetVarDesc* desc = &g_NetVars_1685a01a0[idx];
    if (!desc->ptr00 || static_cast<u32>(desc->kind08) >= 5u)
        return false;
    NetEnt* ent = LookupNetEnt_14088B0F0(ctx, desc);
    if (!ent)
        return false;
    switch (desc->type0C)
    {
    case 0:
        *out = ent->vtbl->GetBool(ent, desc->arg10);
        return true;
    case 1:
    case 2:
        *out = ent->vtbl->GetU16(ent, desc->arg10) != 0;
        return true;
    case 3:
        *out = ent->vtbl->GetI32(ent, desc->arg10) != 0;
        return true;
    case 4:
    case 5:
    case 6:
    case 7:
        return false;
    default:
        return true;
    }
}

// @decomp va=0x1408cee50 symbol=IsEntityActiveState_1408CEE50 status=cleaned name=sub_1408cee50 subsys=client_entities
DECOMP_NOINLINE bool IsEntityActiveState_1408CEE50(u8* self)
{
    if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x4d8))(self))
        return true;
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x598))(self))
        return false;
    s64 idx = *reinterpret_cast<s32*>(self + 0x1a34);
    s32 state = *reinterpret_cast<s32*>(g_pPlayerTable_16570c5c0 + idx * 0x1ac8 + 0xf90);
    switch (state)
    {
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 15:
    case 16:
        return true;
    default:
        return false;
    }
}

// @decomp va=0x1407be9c0 symbol=GetAISettingValue_1407BE9C0 status=cleaned name=sub_1407be9c0 subsys=client_entities
DECOMP_NOINLINE void* GetAISettingValue_1407BE9C0(EntAISet* self, u32* out, const char* name)
{
    AISettingEntry* entry = &g_pAISettings_16570c5c0[self->index1A34];
    out[3] = 0;
    *reinterpret_cast<u64*>(out) = 0;
    void* kv = entry->kv;
    if (!kv)
    {
        s32 idx = self->netIndex;
        Error_1408DDB70("AI setting not set for '%s' %d", GetEntName_1407DC230(self), idx);
        return out;
    }
    void* key = FindKey_1404744E0(kv, name, false);
    if (key)
        ParseKV_140C47290(key, out);
    return out;
}

// @decomp va=0x140804c10 symbol=PlayEntitySound_140804C10 status=cleaned name=sub_140804c10 subsys=client_entities
DECOMP_NOINLINE void PlayEntitySound_140804C10(void* self, const char* name, const char* alt)
{
    if (*name == '\0' && *alt == '\0')
        return;
    s32 saved = g_pAudioMgr_14d415020->vtbl->Save(g_pAudioMgr_14d415020);
    if (*name != '\0' && (!g_bPredicting_1423312e8 || g_bPredFlag_1423312f8))
        SetSound_1409A7570(self, name);
    g_pAudioMgr_14d415020->vtbl->Restore(g_pAudioMgr_14d415020, saved);
    g_pAudioMgr_14d415020->vtbl->Flush(g_pAudioMgr_14d415020, 0, 1);
}

// @decomp va=0x1407a1e20 symbol=ChunkQueue_Drain_1407A1E20 status=cleaned name=sub_1407a1e20 subsys=client_entities
DECOMP_NOINLINE void ChunkQueue_Drain_1407A1E20(ChunkQueue* self)
{
    ChunkHdr* cur = self->cur;
    u32 h = self->head;
    while (h != cur->used)
    {
        u8* item = cur->data + h;
        typedef void* (*ItemFn)(u8*);
        ItemFn fn = *reinterpret_cast<ItemFn*>(item);
        u8* next = static_cast<u8*>(fn(item + 8));
        u32 off = static_cast<u32>(next - reinterpret_cast<u8*>(self->cur) - 0x10);
        ChunkHdr* c = self->cur;
        if (off < c->used)
        {
            self->head = off;
        }
        else if (c->next)
        {
            self->cur = c->next;
            self->head = 0;
            self->pool->FreeChunk(self->pool, c);
        }
        else
        {
            c->used = 0;
            self->head = 0;
        }
        cur = self->cur;
        h = self->head;
    }
}

// @decomp va=0x140888dd0 symbol=AllocNetworkVarSlot_140888DD0 status=cleaned name=sub_140888dd0 subsys=client_entities
DECOMP_NOINLINE s32 AllocNetworkVarSlot_140888DD0(NetworkCategory* category, s32 slot, const char* name)
{
    s32 current = category->used[slot];
    s32 maximum = category->limit[slot];
    if (current >= maximum)
    {
        s64 index = category - g_Categories_1685ae020;
        Error_1408DDB70("Too many script networked %s in category \"%s\" (max %d, see console for list)", name, g_CatNames_14131a440[index], maximum);
        return -1;
    }
    category->used[slot] = current + 1;
    return current;
}

// @decomp va=0x140937b30 symbol=ReleasePanelPair_140937B30 status=cleaned name=sub_140937b30 subsys=client_entities
DECOMP_NOINLINE void ReleasePanelPair_140937B30(Obj937* self)
{
    if (!self->vtbl->Check8E0(self))
        return;
    if (self->vtbl->Check140(self))
        self->vtbl->Fn230(self);
    for (s32 i = 0; i < 2; ++i)
    {
        if (self->subs[i])
            self->subs[i]->vtbl->Release(self->subs[i], 2);
    }
}

// @decomp va=0x1406928a0 symbol=ClientObj6928_Ctor_1406928A0 status=cleaned name=sub_1406928a0 subsys=client_entities
DECOMP_NOINLINE ClientObj6928* ClientObj6928_Ctor_1406928A0(ClientObj6928* self)
{
    BaseInit_14062B7E0(self);
    self->vtbl00 = &g_Vtbl0_1413cfa50;
    *reinterpret_cast<u8*>(&self->val1302) = 0;
    *(reinterpret_cast<u8*>(&self->val1302) + 1) = 0;
    self->vtbl10 = &g_Vtbl10_1413d2948;
    self->vtbl18 = &g_Vtbl18_1413e7718;
    self->vtbl20 = &g_Vtbl20_1413d0488;
    self->vtbl28 = &g_Vtbl28_1413d1f20;
    self->val1304 = 0xffffffffu;
    self->val1320 = 0xffffffffu;
    return self;
}

// @decomp va=0x14092c820 symbol=FindOrLoadUIResource_14092C820 status=cleaned name=sub_14092c820 subsys=client_entities
DECOMP_NOINLINE s32 FindOrLoadUIResource_14092C820(void*, const char* name)
{
    s32 id = g_pUI92C_14d40b3b0->vtbl->Find(g_pUI92C_14d40b3b0, name);
    if (id == -1)
    {
        id = g_pUI92C_14d40b3b0->vtbl->Alloc(g_pUI92C_14d40b3b0, 0);
        g_pUI92C_14d40b3b0->vtbl->Load(g_pUI92C_14d40b3b0, id, name, 1, false);
    }
    return id;
}

// @decomp va=0x140674a10 symbol=HasAnyGlobalHandle_140674A10 status=cleaned name=sub_140674a10 subsys=client_entities
DECOMP_NOINLINE bool HasAnyGlobalHandle_140674A10()
{
    u32* p = g_GlobalHandles_14172e9cc;
    while (true)
    {
        u32 h = *p;
        if (h != 0xffffffffu)
        {
            EntHandleEntry* e = &g_EntList_141f33f58[static_cast<u16>(h)];
            if (e->serial == (h >> 16) && e->ptr)
                return true;
        }
        ++p;
        if (p != g_GlobalHandles_14172e9cc)
            return false;
    }
}

} // extern "C"
