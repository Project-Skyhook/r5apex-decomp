#include "tier0/pointer_bits.h"
#include "tier0/wide_bits.h"
// @decomp-ltcg
#include "tier0/platform.h"
#include <malloc.h>
#include <string.h>

namespace PendingLoads
{
struct Request
{
    int id;
    byte index;
    byte pad[3];
    void *buffer;
    s64 capacity, growth, size;
    byte pad2[8];
    int asset;
};
struct Queue
{
    Request *requests;
    s64 capacity, growth;
    int count;
};
struct Slot
{
    byte pad[12];
    int id;
    byte pad2[36];
    unsigned error;
    byte pad3[6];
    byte status;
    byte reserved;
};
struct Manager
{
    byte pad[0x4000];
    Slot slots[256];
};
struct Allocator
{
    struct Table
    {
        void *reserved;
        void *(*Alloc)(Allocator*, size_t);
        void *pad[3];
        void (*Free)(Allocator*,void*);
    } *vt;
};
extern "C"
{
    extern Manager g_Manager_167215200;
    extern Queue g_Queue_142348AE0;
    extern byte g_Pool_16721D240[],g_Lock_16721D260[];
    extern Allocator *g_MemAlloc_14D40B538;
    Allocator *GetAllocator_140462930();
    void Error_140437B60(const char*,...);
    void Close_140439400(int);
    void ReleaseSlot_140436450(void*,int);
    __declspec(dllimport) void AcquireSRWLockExclusive(void*);
    __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
}
struct Asset {
    byte pad[0x128];
    int remaining;
    const byte* data;
    byte tail[0x50];
};
static_assert(sizeof(Asset) == 0x188, "Asset stride");
struct Effect {
    byte data[0x50];
    int entity, attachment;
    float scale;
    byte data5C[0x1c];
    int flags, system;
    byte data80[0xc];
    int owner;
    byte data90[0x18];
};
static_assert(sizeof(Effect) == 0xa8, "Effect stride");
struct Strings {
    struct Table {
        void* pad[8];
        int (*Add)(Strings*, bool, const char*, int, const void*);
        int (*Find)(Strings*, const char*);
    }* vt;
};
struct Entity { byte pad[0x9e8]; u64 mask; };
struct EntityEntry {
    Entity* entity;
    int serial;
    byte pad[20];
};
struct Handle {
    struct Table {
        void* pad[6];
        Entity* (*Resolve)(Handle*);
    }* vt;
};
struct Resolver {
    struct Table {
        void* pad[3];
        Handle* (*Get)(Resolver*, int*);
    }* vt;
};
struct Config { byte pad[0x6c]; int enabled; };
struct ParticleInfo { byte pad[0x28]; int index, asset; };
struct Particle { byte pad[0xb8]; ParticleInfo* info; };

extern "C" {
    extern Asset* g_Assets_142348AC0;
    extern u16 g_State_142348AA0;
    extern Strings* g_ParticleNames_14D414768;
    extern unsigned g_EntityHandle_14172E9CC;
    extern EntityEntry g_Entities_141F33F58[];
    extern Resolver g_Resolver_1421B3FA8;
    extern Config* g_Config_1422E44C8;
    extern int g_EffectCount_16432AAC0;
    extern bool g_QueueEnabled_16432AAC4;
    extern Effect g_Effects_16432AAC8[32];
    extern byte g_EffectLock_16432BFC8[];
    __declspec(dllimport) void EnterCriticalSection(void*);
    __declspec(dllimport) void LeaveCriticalSection(void*);
    void Warning_1408DDB70(const char*, ...);
    void CopyEffect_1406449B0(Effect*, const Effect*);
    Particle* CreateParticle_140646800(Effect*, int);
    ParticleInfo* InitInfo_1405A8970(void*);
    void SetParticleFlag_1405A8AA0(Particle*, bool);
    void BindParticle_140645200(Particle*, const byte**, int*, int);
}

static bool ShouldDisplay()
{
    unsigned handle = g_EntityHandle_14172E9CC;
    Entity* entity = nullptr;
    if (handle != ~0u)
    {
        EntityEntry& entry = g_Entities_141F33F58[handle & 0xffff];
        if (entry.serial == int(handle >> 16))
            entity = entry.entity;
    }
    int id = -1;
    Handle* current = g_Resolver_1421B3FA8.vt->Get(&g_Resolver_1421B3FA8, &id);
    Entity* viewer = current ? current->vt->Resolve(current) : nullptr;
    return !entity || !viewer || (entity->mask & viewer->mask) != 0;
}

// Records are packed in the asset stream, with a variable amount of trailing data.
static DECOMP_NOINLINE void Process_140645710(void*, int assetIndex)
{
    Asset& asset = g_Assets_142348AC0[assetIndex];
    g_State_142348AA0 = 0x100;
    const byte* data = asset.data;
    unsigned magic;
    memcpy(&magic, data, sizeof(magic));
    if (magic != 0x12340007)
        return;
    memcpy(&asset.remaining, data + 4, sizeof(asset.remaining));
    const byte* cursor = data + 12;
    int processed = 0;
    for (int index = 0; processed < asset.remaining; ++index)
    {
        const byte* record = cursor;
        u64 extra;
        memcpy(&extra, record + 8, sizeof(extra));
        cursor += 0x210 + extra;
        if (!(record[0x1c] & 1))
            continue;

        const char* name = reinterpret_cast<const char*>(record + 0x2d);
        Strings* table = g_ParticleNames_14D414768;
        table->vt->Add(table, false, name, -1, nullptr);
        int system = 0;
        if (*name)
        {
            table = g_ParticleNames_14D414768;
            system = table->vt->Find(table, name);
            if (system == 0xffff)
            {
                Warning_1408DDB70("Client: Missing precache for particle system \"%s\"!\n", name);
                system = 0;
            }
        }
        if (system && ShouldDisplay())
        {
            Effect effect = {};
            effect.entity = effect.attachment = effect.owner = -1;
            effect.scale = 1.0f;
            effect.flags = 1;
            effect.system = system;
            if (g_Config_1422E44C8->enabled && g_QueueEnabled_16432AAC4 && g_EffectCount_16432AAC0 < 32)
            {
                CopyEffect_1406449B0(&g_Effects_16432AAC8[g_EffectCount_16432AAC0], &effect);
                ++g_EffectCount_16432AAC0;
            }
            else
            {
                EnterCriticalSection(g_EffectLock_16432BFC8);
                Particle* particle = CreateParticle_140646800(&effect, -1);
                LeaveCriticalSection(g_EffectLock_16432BFC8);
                if (particle)
                {
                    if (!g_MemAlloc_14D40B538)
                        g_MemAlloc_14D40B538 = GetAllocator_140462930();
                    void* memory = g_MemAlloc_14D40B538->vt->Alloc(g_MemAlloc_14D40B538, 0xb8);
                    if (!memory)
                        return;
                    particle->info = InitInfo_1405A8970(memory);
                    particle->info->index = index;
                    particle->info->asset = assetIndex;
                    SetParticleFlag_1405A8AA0(particle, (record[0x1c] & 4) != 0);
                    int savedIndex = index;
                    BindParticle_140645200(particle, &record, &savedIndex, assetIndex);
                    ++processed;
                    continue;
                }
            }
        }
        --asset.remaining;
    }
}

static FORCEINLINE void Remove(int i)
{
    Request *list = g_Queue_142348AE0.requests;
    list[i].size = 0;
    if (list[i].growth >= 0)
    {
        if (list[i].buffer)
        {
            if (!g_MemAlloc_14D40B538)
                g_MemAlloc_14D40B538 = GetAllocator_140462930();
            g_MemAlloc_14D40B538->vt->Free(g_MemAlloc_14D40B538,list[i].buffer);
            list[i].buffer = nullptr;
        }
        list[i].capacity = 0;
    }
    s64 numInput = g_Queue_142348AE0.count - i - 1;
    const s64 num = WideOps::ThroughCarry(numInput);
    if (num > 0)
        memmove(g_Queue_142348AE0.requests+i,g_Queue_142348AE0.requests+(i+1),num*sizeof(Request));
    --g_Queue_142348AE0.count;
}

// @decomp va=0x140645a60 symbol=DrainPendingLoads_140645A60 status=cleaned name=sub_140645a60 subsys=client_entities
extern "C" void DrainPendingLoads_140645A60()
{
    int count = g_Queue_142348AE0.count;
    if (!count)
        return;
    void *scratch = _alloca(512);
    for (int i = 0; i < count; ++i)
    {
        Request &request = g_Queue_142348AE0.requests[i];
        Slot &slot = g_Manager_167215200.slots[(*PointerOps::ThroughSimd(&request.index))];
        byte status = slot.status;
        if (status)
        {
            if (status == 2 && slot.error != 0x8716253)
                Error_140437B60("Error 0x%08x",slot.error);
            Close_140439400(slot.id);
            AcquireSRWLockExclusive(g_Lock_16721D260);
            ReleaseSlot_140436450(g_Pool_16721D240,int(&slot - g_Manager_167215200.slots));
            ReleaseSRWLockExclusive(g_Lock_16721D260);
        }
        if (status == 1)
        {
            Process_140645710(scratch,request.asset);
            Close_140439400(request.id);
            Remove(i);
            --i;
            --count;
        }
    }
}
}
