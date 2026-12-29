#include "tier0/platform.h"
#include <intrin.h>
namespace
{
#pragma pack(push, 1)
struct Entry
{
    unsigned short next;
    byte gap[6];
    unsigned short event;
    byte padding[62];
};
struct Event
{
    u64 reserved, id;
    unsigned short type, next;
    byte pad[11];
    byte flags;
};
struct Audio
{
    byte reserved[0xf8];
    void* queue;
    byte pad[0xadc - 0x100];
    byte entries[0x29326 - 0xadc];
    unsigned short heads[8];
    byte gap[0x2a380 - 0x29336];
    Event events[1]; // Variable-length event pool.
};
#pragma pack(pop)
static_assert(sizeof(Entry) == 72 && sizeof(Event) == 32, "Audio pool strides");

extern "C" Audio g_Audio_1655B9600;
extern "C" void ClearEntry_1409522B0(unsigned short);
extern "C" void Flush_1409524D0();
extern "C" __declspec(dllimport) void MilesQueueEventFilterId(void*, u64);
extern "C" __declspec(dllimport) void MilesQueueEventRun(void*, const char*);

static FORCEINLINE Entry* Lookup(unsigned short index)
{
    if (!index)
        return nullptr;
    return reinterpret_cast<Entry*>(g_Audio_1655B9600.entries) + index;
}

static FORCEINLINE Event* LookupEvent(unsigned short index)
{
    if (!index)
        return nullptr;
    return &g_Audio_1655B9600.events[index];
}
}

// @decomp va=0x14095b5c0 symbol=StopQueuedSounds_14095B5C0 status=cleaned name=StopQueuedSounds subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void StopQueuedSounds_14095B5C0()
{
    auto& audio = g_Audio_1655B9600;
    for (auto* head = audio.heads + 4; head != audio.heads + 8; ++head)
    {
        auto index = *head;
        while (index)
        {
            auto next = Lookup(index)->next;
            ClearEntry_1409522B0(index);
            index = next;
        }
    }
    for (auto* head = audio.heads; head != audio.heads + 8; ++head)
    {
        auto index = *head;
        while (index)
        {
            auto next = Lookup(index)->next;
            auto event = Lookup(index)->event;
            while (event)
            {
                auto following = LookupEvent(event)->next;
                if (!(LookupEvent(event)->flags & 4))
                {
                    MilesQueueEventFilterId(audio.queue, LookupEvent(event)->id);
                    MilesQueueEventRun(audio.queue, "STOPNOW");
                }
                event = following;
            }
            index = next;
        }
    }
    Flush_1409524D0();
}
