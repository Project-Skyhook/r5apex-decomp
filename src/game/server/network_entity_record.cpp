// Server networked entity record advance and player timestamp recorder.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace NetworkEntityRecord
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


struct Slot
{
    u8* entity;
    u32 serial;
    u8 reserved[36];
};
extern "C" Slot g_slots_14241F1A8[];
extern "C" void UpdateRecord_140C1BB40(u8*, u8*, int, u8);

static FORCEINLINE u8* Resolve(u32 handle)
{
    if (handle != 0xffffffff)
    {
        Slot& slot = g_slots_14241F1A8[u16(handle)];
        if (slot.serial == handle >> 16)
            return slot.entity;
    }
    return nullptr;
}
}
using namespace NetworkEntityRecord;

// @decomp va=0x140c2eb30 symbol=AdvanceRecord_140C2EB30 status=cleaned name=AdvanceRecord subsys=server_and_world
extern "C" DECOMP_NOINLINE void AdvanceRecord_140C2EB30(u8* entity)
{
    NetworkStateChanged(entity);
    entity[0xb14] = (entity[0xb14] + 1) & 15;
    if (!Resolve(*reinterpret_cast<u32*>(entity + 0x310)))
        UpdateRecord_140C1BB40(entity + 0xb20, entity, *reinterpret_cast<int*>(entity + 0xb10), entity[0xb1c]);
}

// @decomp va=0x140dd4e10 symbol=RecordOtherTime_140DD4E10 status=cleaned name=CPlayer::RecordOtherTime subsys=server_and_world
extern "C" DECOMP_NOINLINE void RecordOtherTime_140DD4E10(u8* entity, u8* other)
{
    if (other != entity)
    {
        EntityList* globals = g_entityList;
        float& time = *reinterpret_cast<float*>(entity + 0x6274);
        if (time != globals->time)
        {
            NetworkStateChanged(entity);
            time = globals->time;
        }
    }
}
