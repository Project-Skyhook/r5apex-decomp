#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <new>

namespace
{
struct PacketHeader
{
    u32 byteSize;
    u32 reserved;
    u32 flags;
    u16 count;
    u16 padding;
};

struct Record
{
    u32 id;
    float x, y;
    u32 flags;
};

static_assert(sizeof(PacketHeader) == 16 && sizeof(Record) == 16, "Physics packet layout");

struct PacketSource
{
    byte pad00[0x10];
    Record** records;
    byte pad18[8];
    Record** entries;
    int recordCount;
    int pad2c;
    int entryCount;
    byte pad34[12];
    PacketHeader* packet;
};
}

// @decomp va=0x14054d700 symbol=SerializePacket_14054D700 status=cleaned name=SerializePacket subsys=physics
extern "C" DECOMP_NOINLINE void SerializePacket_14054D700(PacketSource* selfInput, void* memory)
{
    byte* buffer = static_cast<byte*>(memory);
    auto* header = reinterpret_cast<PacketHeader*>(buffer);
    PacketSource* self = PointerOps::ThroughSimd(selfInput);
    self->packet = header;
    ::new (header) PacketHeader();
    header->count = static_cast<u16>(self->entryCount);
    byte* cursor = buffer + sizeof(PacketHeader);
    for (int i = 0; i < self->entryCount; ++i)
    {
        ::new (cursor) Record(*self->entries[i]);
        cursor += sizeof(Record);
    }

    header->byteSize = static_cast<u32>(reinterpret_cast<uintp>(cursor) - reinterpret_cast<uintp>(header));
    for (int i = 0; i < self->recordCount; ++i)
    {
        Record* output = ::new (cursor) Record;
        output->flags = 0;
        const Record* record = self->records[i];
        const u32 id = record->id;
        const float x = record->x;
        const float y = record->y;
        output->id = id;
        output->x = x;
        output->y = y;
        output->flags = record->flags;
        cursor += sizeof(Record);
    }
    header->flags &= 0xf3u;
    const int words = static_cast<int>(reinterpret_cast<uintp>(cursor) - reinterpret_cast<uintp>(header)) >> 4;
    header->flags |= (static_cast<u32>(words) << 8) | 4u;
}
