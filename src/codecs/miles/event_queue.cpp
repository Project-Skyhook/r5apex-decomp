#include "vscript/script_numeric.h"

namespace
{
struct Event
{
    u64 reserved;
    u64 id;
    byte state[10];
    u16 next;
    byte tail[2];
    byte flags;
    byte stateFlags;
};
static_assert(sizeof(Event) == 32, "Event stride");

struct SoundSystem
{
    byte header[0xf8];
    void* queue;
    byte pad[0x2a380 - 0x100];
    Event events[1536];
    byte gap[0x2c];
    u16 buckets[2048];
};

extern "C" SoundSystem g_SoundSystem_1655B9600;
extern "C" __declspec(dllimport) void MilesQueueUpdateEventVolume(void*, u64, float);
extern "C" __declspec(dllimport) void MilesQueueEventSignal(void*, u64, const char*);

static FORCEINLINE u16 FindEvent(u64 id)
{
    u16 index = g_SoundSystem_1655B9600.buckets[id & 0x7ff];
    for (;;)
    {
        Event* e = index ? &g_SoundSystem_1655B9600.events[index] : nullptr;
        if (!e || e->id == id)
            break;
        index = e->next;
    }
    return index;
}
}

// @decomp va=0x14095b7f0 symbol=SetEventVolume_14095B7F0 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SetEventVolume_14095B7F0(u64 id, float volume)
{
    u16 index = FindEvent(id);
    Event* e = index ? &g_SoundSystem_1655B9600.events[index] : nullptr;
    if (e)
        MilesQueueUpdateEventVolume(g_SoundSystem_1655B9600.queue, e->id, volume);
}

// @decomp va=0x14095b860 symbol=SignalEvent_14095B860 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SignalEvent_14095B860(u64 id)
{
    if (u16 index = FindEvent(id))
        MilesQueueEventSignal(g_SoundSystem_1655B9600.queue, g_SoundSystem_1655B9600.events[index].id, "signal");
}

namespace
{
using namespace ScriptNumeric;
extern "C" bool ReadSoundId_1409A80D0(const char*, VM*, u64*);
extern "C" __declspec(dllimport) void MilesQueueEventFilterId(void*, u64);
extern "C" __declspec(dllimport) void MilesQueueEventRun(void*, const char*);
extern "C" u64 g_UIMusic_1693C2A90;
extern "C" void Error_1408DDB70(const char*, ...);

static FORCEINLINE int FinishSoundCall(VM* vm, int result)
{
    SharedState* shared = vm->shared;
    if (shared->hasError)
    {
        SQ_HandleError_141055B50(shared->errorHandler, vm);
        return -1;
    }
    return result;
}

static FORCEINLINE void StopEvent(u64 id, const char* command)
{
    if (u16 index = FindEvent(id))
    {
        MilesQueueEventFilterId(g_SoundSystem_1655B9600.queue, g_SoundSystem_1655B9600.events[index].id);
        MilesQueueEventRun(g_SoundSystem_1655B9600.queue, command);
    }
}
}

// @decomp va=0x1409b61e0 symbol=Script_IsSoundStillPlaying_1409B61E0 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Script_IsSoundStillPlaying_1409B61E0(ScriptNumeric::VM* vm)
{
    u64 id = 0;
    int result = 0;
    if (!ReadSoundId_1409A80D0("IsSoundStillPlaying", vm, &id))
        result = -1;
    else
    {
        SQ_PushBool_141061CD0(vm, FindEvent(id) != 0);
        result = 1;
    }
    return FinishSoundCall(vm, result);
}

// @decomp va=0x1409b6290 symbol=Script_StopSound_1409B6290 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Script_StopSound_1409B6290(ScriptNumeric::VM* vm)
{
    u64 id = 0;
    int result = 0;
    if (!ReadSoundId_1409A80D0("StopSound", vm, &id))
        result = -1;
    else
    {
        StopEvent(id, "STOP");
    }
    return FinishSoundCall(vm, result);
}

// @decomp va=0x1409b6380 symbol=Script_StopSoundImmediately_1409B6380 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Script_StopSoundImmediately_1409B6380(ScriptNumeric::VM* vm)
{
    u64 id = 0;
    int result = 0;
    if (!ReadSoundId_1409A80D0("StopSoundImmediately", vm, &id))
        result = -1;
    else
    {
        StopEvent(id, "STOPNOW");
    }
    return FinishSoundCall(vm, result);
}

// @decomp va=0x1409b6470 symbol=Script_MarkSoundStopped_1409B6470 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Script_MarkSoundStopped_1409B6470(ScriptNumeric::VM* vm)
{
    u64 id = 0;
    int result = 0;
    if (!ReadSoundId_1409A80D0("StopSoundImmediately", vm, &id))
        result = -1;
    else
    {
        u16 index = FindEvent(id);
        Event* e = index ? &g_SoundSystem_1655B9600.events[index] : nullptr;
        if (e)
        {
            e->flags |= 0x80;
            e->stateFlags |= 1;
        }
    }
    return FinishSoundCall(vm, result);
}

// @decomp va=0x1409b6800 symbol=Script_StopUIMusic_1409B6800 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Script_StopUIMusic_1409B6800(ScriptNumeric::VM* vm)
{
    int count = vm->top - *reinterpret_cast<const u32*>(vm->pad + 0x54) - 1;
    int result;
    if (count)
    {
        Error_1408DDB70("%s: Wrong number of arguments (wanted %d, got %d.)\n", "StopUIMusic", 0, count);
        result = -1;
    }
    else
    {
        if (g_UIMusic_1693C2A90)
            StopEvent(g_UIMusic_1693C2A90, "STOP");
        g_UIMusic_1693C2A90 = 0;
        result = 0;
    }
    return FinishSoundCall(vm, result);
}

// @decomp va=0x1406cad00 symbol=StopClientSound_1406CAD00 status=cleaned name=StopClientSound subsys=client_entities
extern "C" DECOMP_NOINLINE void StopClientSound_1406CAD00(u8* self)
{
    constexpr u64 invalid = 0x11cb22cb33cb4402ULL;
    u64& id = *reinterpret_cast<u64*>(self + 0xa18);
    if (id != invalid)
    {
        StopEvent(id, "STOP");
        id = invalid;
        self[0xa11] = 0;
    }
}

// @decomp va=0x1409e6b50 symbol=StopWeaponEvent_1409E6B50 status=cleaned name=StopWeaponEvent subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StopWeaponEvent_1409E6B50(byte* weapon)
{
    constexpr u64 invalid = 0x11cb22cb33cb4402ull;
    u64& event = *reinterpret_cast<u64*>(weapon + 0x2598);
    if (event != invalid)
    {
        StopEvent(event, "STOP");
        event = invalid;
    }
}
