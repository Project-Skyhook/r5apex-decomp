// Compare server frames, using cached data when either tick is available.
// @decomp-ltcg
#include "tier0/platform.h"
#include <windows.h>

namespace ServerFrameCache
{
struct Slot { int tick; byte pad[32]; };
struct Cache
{
    bool enabled;
    byte pad[7];
    unsigned capacity;
    byte gap[20];
    Slot* data;

    FORCEINLINE Slot* Find(int client, int tick)
    {
        if (tick == -1)
            return nullptr;
        int index = capacity * client + unsigned(tick) % capacity;
        Slot& slot = data[index];
        return slot.tick == tick ? &slot : nullptr;
    }
};
struct Frame { byte pad[8]; int* tick; };
struct Globals { byte pad[0x80]; Cache* cache; };
struct Stats { float hit; float miss; byte gap[52]; };
struct History { byte pad[0x2da36f0]; Stats stats[1]; };
extern "C" Globals* globals_14D4EC368;
extern "C" History history_16073AE00;
extern "C" unsigned current_1634DE4C4;
extern "C" CRITICAL_SECTION lock_1634E13A8;
extern "C" u8 CompareCached(int, Frame*, Slot*, Frame*, Slot*, void*);
extern "C" u8 CompareUncached(int, Frame*, Frame*, void*);

static DECOMP_NOINLINE u8 Cached_140D5C990(void*, int client, Frame* a, Slot* first, Frame* b, Slot* second, void* out)
{
    return CompareCached(client, a, first, b, second, out);
}

static DECOMP_NOINLINE u8 Uncached_140D5C710(void*, int client, Frame* a, Frame* b, void* out)
{
    return CompareUncached(client, a, b, out);
}

extern "C" __declspec(dllexport) bool CompareWithSlots(int client, Frame* a, Slot* first, Frame* b, Slot* second, void* out)
{
    return Cached_140D5C990(nullptr, client, a, first, b, second, out);
}

extern "C" __declspec(dllexport) bool CompareWithoutSlots(int client, Frame* a, Frame* b, void* out)
{
    return Uncached_140D5C710(nullptr, client, a, b, out);
}
}
using namespace ServerFrameCache;

// @decomp va=0x140d5d220 symbol=CompareFrames_140D5D220 status=cleaned name=CServerGameEnts::CompareFrames subsys=server_and_world
extern "C" u8 CompareFrames_140D5D220(void*, int client, Frame* a, Frame* b, void* out)
{
    u8 result;
    Cache* cache = globals_14D4EC368->cache;
    if (cache->enabled)
    {
        Slot* second = cache->Find(client, *b->tick);
        Slot* first = cache->Find(client, *a->tick);
        if (second || first)
        {
            EnterCriticalSection(&lock_1634E13A8);
            history_16073AE00.stats[current_1634DE4C4].hit += 1.0f;
            LeaveCriticalSection(&lock_1634E13A8);
            result = Cached_140D5C990(nullptr, client, a, first, b, second, out);
            if (result)
                goto success;
            goto done;
        }
    }
    EnterCriticalSection(&lock_1634E13A8);
    history_16073AE00.stats[current_1634DE4C4].miss += 1.0f;
    LeaveCriticalSection(&lock_1634E13A8);
    result = Uncached_140D5C710(nullptr, client, a, b, out);
    if (result)
    {
success:
        result = 1;
    }
done:
    return result;
}
