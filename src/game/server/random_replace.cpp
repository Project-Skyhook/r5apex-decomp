#include <cassert>
#include <intrin.h>
#include <stddef.h>
#include "tier0/platform.h"

namespace RandomReplace
{
struct EHandle
{
    u32 m_Index;
};

struct CommandArgs
{
    byte pad00[0x04];
    s32 m_nArgc;            // +0x04
    byte pad08[0x410];
    const char* arguments[4]; // +0x418
};

struct BaseEntity
{
    struct Methods
    {
        void* reserved;
        void (*Destroy)(BaseEntity*, u32);
        void* other[0x430 / 8 - 2];
        void (*UpdateOnRemove)(BaseEntity*);
    }* methods;
    u32 m_hRef;      // +0x08
    byte pad0C[0x40 - 0x0c];
    byte removalInterface[0x230 - 0x40];
    u32 m_iEFlags;   // +0x230
};

struct SpawnerEntry;
using Callback = BaseEntity* (*)(SpawnerEntry*);
struct SpawnerEntry
{
    byte pad00[0x08];
    Callback m_pSpawnFn;
};

struct HandleVec
{
    EHandle* m_pMemory;
    s64 m_Capacity;
    s64 m_GrowSize;
    s32 m_Size;
};

struct SpawnerVec
{
    SpawnerEntry** m_pMemory;
    s64 m_Capacity;
    s64 m_GrowSize;
    s32 m_Size;
};

struct RandomStream
{
    struct Methods
    {
        void* reserved[3];
        s32 (*RandomInt)(RandomStream*, s32, s32);
    }* methods;
    __forceinline s32 RandomInt(s32 low, s32 high)
    {
        return methods->RandomInt(this, low, high);
    }
};

extern "C" RandomStream g_Random_14241D000;
struct Entry { BaseEntity* entity; u32 serial; byte reserved[36]; };
extern "C" Entry g_EntInfoList_14241F1A8[];
extern "C" const char g_Empty_141324120[];
extern "C" s32 g_bInDestroy_14D4ECC74;
extern "C" HandleVec g_Entities_165D2CE48;
extern "C" SpawnerVec g_Spawners_165D2D160;
extern "C" s32 Atoi_1411ADD80(const char* s);
extern "C" void UTIL_Remove_140E37010(void* ent);

static __forceinline BaseEntity* ResolveHandle(const u32& index)
{
    if (index == 0xffffffffu)
        return nullptr;
    u32 idx = u16(index);
    u32 serial = index >> 16;
    const auto& slot = g_EntInfoList_14241F1A8[idx];
    return slot.serial == serial ? slot.entity : nullptr;
}

static_assert(sizeof(Entry) == 0x30, "Entity handle table stride");
static_assert(offsetof(BaseEntity, m_iEFlags) == 0x230, "Entity flags");
static_assert(offsetof(BaseEntity::Methods, UpdateOnRemove) == 0x430, "UpdateOnRemove slot");
} // namespace RandomReplace

// @decomp va=0x140e1bb70 size=390 symbol=Cmd_RandomReplace_140E1BB70 status=cleaned name=sub_140e1bb70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Cmd_RandomReplace_140E1BB70(RandomReplace::CommandArgs* args)
{
    using namespace RandomReplace;
    if (args->m_nArgc < 3 || g_Entities_165D2CE48.m_Size == 0)
        return;

    assert(g_Spawners_165D2D160.m_Size > 0);
    s32 minVal = Atoi_1411ADD80(args->arguments[0]);
    const char* maxStr = g_Empty_141324120;
    if (args->m_nArgc > 2)
        maxStr = args->arguments[1];
    s32 maxVal = Atoi_1411ADD80(maxStr);
    s32 count = g_Random_14241D000.RandomInt(minVal, maxVal);
    for (s32 i = 0; i < count; ++i)
    {
        s32 entIdx = g_Random_14241D000.RandomInt(0, g_Entities_165D2CE48.m_Size - 1);
        BaseEntity* ent = ResolveHandle(g_Entities_165D2CE48.m_pMemory[entIdx].m_Index);
        if (ent && ResolveHandle(g_Entities_165D2CE48.m_pMemory[entIdx].m_Index)
                && !(ent->m_iEFlags & 1))
        {
            _ReadWriteBarrier();
            if (g_bInDestroy_14D4ECC74)
            {
                UTIL_Remove_140E37010(ent->removalInterface);
            }
            else
            {
                ent->m_iEFlags |= 1;
                ent->methods->UpdateOnRemove(ent);
                ent->methods->Destroy(ent, 1);
            }
        }

        s32 spawnerIdx = g_Random_14241D000.RandomInt(0, g_Spawners_165D2D160.m_Size - 1);
        SpawnerEntry* spawner = g_Spawners_165D2D160.m_pMemory[spawnerIdx];
        EHandle& slot = g_Entities_165D2CE48.m_pMemory[entIdx];
        // The destination is selected before the spawn callback runs.
        struct Spawn
        {
            SpawnerEntry* object;
            Callback fn;
            EHandle* slot;
        };
        Spawn spawn = { spawner, spawner->m_pSpawnFn, &slot };
        BaseEntity* newEnt = spawn.fn(spawn.object);
        spawn.slot->m_Index = newEnt ? newEnt->m_hRef : 0xffffffffu;
    }
}
