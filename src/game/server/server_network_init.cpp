// Server entity spawn, snapshot, rope, and player flag initialization helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerInit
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


extern "C" void Initialize_140CFA810(u8*);
extern "C" void Initialize_140CFAA40(u8*);
extern "C" void Update_140D649B0(u8*);
extern "C" void SetMask_140B72A90(u8*, u32);
extern "C" void AdvanceRecord_140C2EB30(u8*);
extern "C" void Warn_1408DDB70(const char*, ...);

static FORCEINLINE void MarkAndUpdate(u8* entity)
{
    short index = *reinterpret_cast<short*>(entity + 0x58);
    _InterlockedOr16(g_entityList->flags + index + 32, 4);
    Update_140D649B0(entity);
}
}
using namespace ServerInit;

// @decomp va=0x140c03140 symbol=ResetPlayerFlags_140C03140 status=cleaned name=ResetPlayerFlags subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetPlayerFlags_140C03140(u8* entity)
{
    NetworkStateChanged(entity);
    entity[0x67c5] = 0;
    _ReadWriteBarrier();
    if (entity[0x6386])
    {
        entity[0x6386] = 0;
        entity[0x638f] = 1;
    }
}

// @decomp va=0x140c2e560 symbol=InitializeRecord_140C2E560 status=cleaned name=CScriptMoverTrainNode::InitializeRecord subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitializeRecord_140C2E560(u8* entity)
{
    Initialize_140CFA810(entity);
    MarkAndUpdate(entity);
    u8* component = entity + 0x328;
    SetMask_140B72A90(component, *reinterpret_cast<u32*>(component + 0x28) | (1u << 12));
    AdvanceRecord_140C2EB30(entity);
}

// @decomp va=0x140d88e40 symbol=InitializeSnapshot_140D88E40 status=cleaned name=CPlayer::InitializeSnapshot subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitializeSnapshot_140D88E40(u8* entity)
{
    Initialize_140CFAA40(entity);
    MarkAndUpdate(entity);
    *reinterpret_cast<u32*>(entity + 0x5de8) = *reinterpret_cast<u32*>(entity + 0x70);
}

// @decomp va=0x140def5f0 symbol=InitializeFromFlag_140DEF5F0 status=cleaned name=CPostProcessController::InitializeFromFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitializeFromFlag_140DEF5F0(u8* entity)
{
    Initialize_140CFA810(entity);
    Set(entity, 0xb28, u8(entity[0x5b4] & 1));
}

// @decomp va=0x140e03a60 symbol=Rope_SetSubdivisionSliceCount_140E03A60 status=cleaned name=Rope_SetSubdivisionSliceCount subsys=server_and_world
extern "C" DECOMP_NOINLINE void Rope_SetSubdivisionSliceCount_140E03A60(u8* entity, int value)
{
    if (unsigned(value) - 2 >= 12)
        Warn_1408DDB70("Rope_SetSubdivisionSliceCount: invalid value %d. Slice count must be in range of [%d, %d].", value, 2, 12);
    else
        Set(entity, 0xb48, value);
}

// @decomp va=0x140e19040 symbol=InitializeWithFlag_140E19040 status=cleaned name=CDropShipSpawnPoint::InitializeWithFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitializeWithFlag_140E19040(u8* entity)
{
    Initialize_140CFA810(entity);
    Set(entity, 0x5b4, *reinterpret_cast<u32*>(entity + 0x5b4) | 1u);
}
