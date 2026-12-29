// @decomp-flags /fp:precise /d2SSAOptimizer-
// Server CRopeKeyframe parent attachment, precache, and spawn handlers.
#include "tier0/platform.h"
#include <intrin.h>

namespace RopeMaterials
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}


template<typename T>
static FORCEINLINE void Set(u8* entity, size_t offset, T next)
{
    T& field = *reinterpret_cast<T*>(entity + offset);
    if (field != next)
    {
        NetworkStateChanged(entity);
        field = next;
    }
}

struct Vector { float x, y, z; };

struct StringTable;
struct Methods
{
    void* reserved[8];
    int (*add)(StringTable*, bool, const char*, int, const void*);
    int (*lookup)(StringTable*, const char*);
};

struct StringTable { Methods* methods; };
extern "C" StringTable* g_materials_14D4EC4B8;
extern "C" void BaseSpawn_140CFA810(u8*);
extern "C" void SetFlags_140B72A90(u8*, int);
extern "C" void UpdateBounds_140B75090(u8*);
extern "C" void UpdatePartition_140B74D70(u8*);

struct Slot { u8* entity; u32 serial; u8 reserved[36]; };
extern "C" Slot g_slots_14241F1A8[];
extern "C" void SetParent_140CE6680(u8*, u8*, int, int);
extern "C" void QueueThink_140B5CEC0(u8*, float, const char*);
extern "C" void RopeThink_140E05120(u8*);

static FORCEINLINE void Precache(u8* entity)
{
    const char* material = *reinterpret_cast<const char**>(entity + 0xb38);
    if (material && *material)
    {
        g_materials_14D4EC4B8->methods->add(g_materials_14D4EC4B8, true, material, -1, nullptr);
        int index = g_materials_14D4EC4B8->methods->lookup(g_materials_14D4EC4B8, material);
        Set(entity, 0xb40, index != 0xffff ? index : 0);
    }
    else
        Set(entity, 0xb40, -1);
}
}
using namespace RopeMaterials;

// @decomp va=0x140e03b30 symbol=RopeKeyframe_SetParent_140E03B30 status=cleaned name=CRopeKeyframe::vfunc_31 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RopeKeyframe_SetParent_140E03B30(u8* entity, u8* parent, int attachment)
{
    if (attachment < 0)
    {
        attachment = 0;
        if (!*reinterpret_cast<int*>(entity + 0x2f8))
            attachment = *reinterpret_cast<int*>(entity + 0x2fc);
    }
    SetParent_140CE6680(entity, parent, 0, attachment);
    if (parent)
    {
        u32 handle = *reinterpret_cast<u32*>(entity + 0xc98);
        if (handle != 0xffffffff)
        {
            Slot& slot = g_slots_14241F1A8[u16(handle)];
            if (slot.serial == handle >> 16 && slot.entity)
            {
                using GetRope = u8* (*)(u8*);
                u8* rope = (*reinterpret_cast<GetRope**>(slot.entity))[0x1a0 / 8](slot.entity);
                if (rope)
                {
                    using Think = void (*)(u8*);
                    *reinterpret_cast<Think*>(rope + 0x38) = RopeThink_140E05120;
                    QueueThink_140B5CEC0(rope, g_entityList->time, nullptr);
                }
            }
        }
    }
}

// @decomp va=0x140e05420 symbol=RopeKeyframe_Precache_140E05420 status=cleaned name=CRopeKeyframe::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RopeKeyframe_Precache_140E05420(u8* entity)
{
    Precache(entity);
}

// @decomp va=0x140e05510 symbol=RopeKeyframe_Spawn_140E05510 status=cleaned name=CRopeKeyframe::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RopeKeyframe_Spawn_140E05510(u8* entity)
{
    BaseSpawn_140CFA810(entity);
    SetFlags_140B72A90(entity + 0x328, *reinterpret_cast<int*>(entity + 0x350) | 0x4000);
    UpdateBounds_140B75090(entity + 0x328);
    UpdatePartition_140B74D70(entity + 0x328);
    Precache(entity);
}
