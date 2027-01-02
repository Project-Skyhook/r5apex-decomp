// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "networksystem/message_reader.h"
#include "tier0/pointer_bits.h"
#include <cassert>
#include <new>
#include <cstring>

namespace Predicted
{
static FORCEINLINE u32 ReadEventType(MessageReader* reader, int bits, int remaining, u32 data)
{
    assert(bits >= 0 && bits < 32);
    if (remaining >= bits)
    {
        u32 result = data & g_BitMasks_141314490[bits];
        reader->available = remaining - bits;
        if (reader->available)
            reader->word = data >> bits;
        else
        {
            reader->available = 32;
            reader->Grab(false);
        }
        return result;
    }
    else
    {
        u32 result = data;
        bits -= remaining;
        // Grab sets the cached bit count to one on the end marker.
        if (reader->next == reader->end)
            remaining = 1;
        reader->Grab(true);
        if (PointerOps::ThroughSimd(reader)->overflow)
            return 0;
        result |= (reader->word & g_BitMasks_141314490[bits]) << remaining;
        reader->available = 32 - bits;
        reader->word >>= bits;
        return result;
    }
}

struct Vector { float x, y, z; };
struct Timed { unsigned kind; float amount, start, end; };
struct Event
{
    int type;
    int tick;
    union { Vector vector; Timed timed; };
};
static_assert(sizeof(Event) == 24, "Event stride");
extern "C" Event events_142331338[32];
struct Cursor { u64 index : 32, reserved : 32; };
static_assert(sizeof(Cursor) == sizeof(u64), "Event cursor storage");
extern "C" Cursor eventIndex_142331638;
extern "C" int eventBits_165C4D15C;
extern "C" void ReadNormal_14047B860(MessageReader*, Vector*);

// @decomp va=0x140717b40 symbol=CPrediction_PredictedServerEventHandler status=cleaned name=CPrediction::PredictedServerEventHandler subsys=client_entities
extern "C" void CPrediction_PredictedServerEventHandler(void*, void*, void* message)
{
    auto* reader = static_cast<MessageReader*>(message);
    u64 index;
    std::memcpy(&index, &eventIndex_142331638, sizeof(index));
    Event& event = events_142331338[index & 31];
    ++eventIndex_142331638.index;
    const auto* input = static_cast<const volatile MessageReader*>(reader);
    const int remaining = input->available;
    const int bits = eventBits_165C4D15C;
    const char* name = "CPrediction::PredictedServerEventHandler";
    std::memcpy(reader->pad, &name, sizeof(name));
    const u32 data = input->word;
    event.type = ReadEventType(reader, bits, remaining, data);
    switch (event.type)
    {
    case 0:
    {
        const int x = reader->Read(8);
        const int y = reader->Read(7);
        event.vector.x = x * (24.f / 255.f) - 12.f;
        event.vector.y = y * (12.f / 127.f) - 6.f;
        event.vector.z = 0.f;
        break;
    }
    case 1:
    {
        auto* vector = new (&event.vector) Vector;
        ReadNormal_14047B860(reader, vector);
        const float scale = static_cast<int>(reader->Read(12)) * (100000.f / 4095.f);
        vector->x *= scale;
        vector->y *= scale;
        vector->z *= scale;
        break;
    }
    case 2:
        event.timed.kind = byte(reader->Read(8));
        event.timed.amount = byte(reader->Read(8)) / 255.f;
        event.timed.start = static_cast<int>(reader->Read(12)) * (64.f / 4095.f);
        event.timed.end = static_cast<int>(reader->Read(12)) * (64.f / 4095.f);
        break;
    }
}
}
