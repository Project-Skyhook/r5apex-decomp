// @decomp-flags /fp:precise /d2SSAOptimizerCFG-
// @decomp-ltcg
#include <intrin.h>
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace
{
struct CEntInfo
{
    void* m_pEntity;     // +0x00
    s32 m_nSerialNumber; // +0x08
    u8 m_pad0C[0x14];
};

extern "C" u8 g_bFlagA_142348AA0;
extern "C" u8 g_bFlagB_142348AA2;
extern "C" CEntInfo g_EntInfo_141F33F58[];
struct ParticleDefinition
{
    byte reserved[0x1d9];
    bool useSharedCount;
};

struct ParticleCollection
{
    byte reserved[0x5c];
    int count;
    byte reserved60[0x10];
    float startTime;
    byte reserved74[0x24];
    const ParticleDefinition* definition;
    byte reservedA0[0xc8];
    ParticleCollection* next;
    byte reserved170[0x30];
    ParticleCollection* root;
    byte reserved1a8[8];
    u16 sharedCountHandle;
    byte reserved1b2[0x5ee];
    s8 state;
    byte reserved7a1[0xf];
    u32 owner;
};

struct SharedCount
{
    int count;
    u32 generation;
};

struct ParticleManager
{
    byte reserved[0x88];
    const SharedCount* counts;
};

extern "C" const ParticleManager* g_ParticleManager_14D4E6D50;

static DECOMP_NOINLINE int GetParticleCollectionCount_140B19920(const ParticleCollection* collection)
{
    if (collection->definition && collection->definition->useSharedCount)
    {
        const u16 handle = collection->sharedCountHandle;
        return handle != 0xffff ? g_ParticleManager_14D4E6D50->counts[handle].count : 0;
    }
    return collection->count;
}

static FORCEINLINE bool HasOwner(ParticleCollection* target)
{
    u32 handle;
    _addcarry_u32(0, target->owner, 0, &handle);
    if (handle == 0xffffffffu)
        return false;
    const auto index = static_cast<u16>(handle);
    const auto* table = g_EntInfo_141F33F58;
    const auto& info = table[index];
    const int serial = static_cast<int>(handle >> 16);
    return info.m_nSerialNumber == serial && info.m_pEntity;
}
}

// @decomp va=0x14072c6c0 symbol=Target_CheckVisible_14072C6C0 status=cleaned name=TargetCheckVisible subsys=client_entities
extern "C" DECOMP_NOINLINE bool Target_CheckVisible_14072C6C0(float curTime, ParticleCollection* target)
{
    target = PointerOps::ThroughCarry(target);
    if (g_bFlagA_142348AA0 && !g_bFlagB_142348AA2)
        return false;

    if (target->startTime > curTime)
        return false;

    if (!HasOwner(target))
        return false;

    if (target->state < 0)
        return false;

    if (GetParticleCollectionCount_140B19920(target))
        return true;

    for (ParticleCollection* node = target->root; node; node = node->next)
    {
        if (GetParticleCollectionCount_140B19920(node))
            return true;
    }

    return false;
}
