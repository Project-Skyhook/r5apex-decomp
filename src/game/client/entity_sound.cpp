#include "game/shared/entity_handle.h"
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct SoundSource
{
    float id[4];
    int refs;
};

struct Entity
{
    struct Functions
    {
        void* pad[64];
        void (*onRemove)(Entity*);
    } *vtable;
    byte pad[0x38 - 8];
    int index;
    byte pad1[0x58 - 0x3C];
    unsigned flags;
    byte pad2[0x80 - 0x5C];
    SoundSource* source;
    byte pad3[8];
    bool active;
    byte pad4[7];
    unsigned soundFlags;
    byte pad5[0x394 - 0x9C];
    byte mask;
    byte pad6[0x3DC - 0x395];
    int owner;
    byte pad7[0x452 - 0x3E0];
    u16 pending;
    byte pad8[0x630 - 0x454];
    bool listed;
    byte pad9[0x731 - 0x631];
    bool dormant;
    byte pad10[0x9C8 - 0x732];
    void* effect;
    void* attachment;
};

struct Slot
{
    Entity* entity;
    unsigned serial;
    byte pad[20];
};
struct Registry
{
    byte pad[0x200050];
    Entity* entries[65536];
    s64 count;

    FORCEINLINE s64 Find(Entity* entity)
    {
        for (s64 i = 0; i < count; ++i)
            if (entries[i] == entity)
                return i;
        return -1;
    }
};

struct EntityList
{
    Entity** entries;
    byte pad[16];
    int count;

    FORCEINLINE int Find(Entity* item)
    {
        int index = 0;
        if (index >= count)
            return -1;
        Entity** iter = entries;
        for (; index < count; ++index, ++iter)
            if (*iter == item)
                return index;
        return -1;
    }

    FORCEINLINE void FastRemove(Entity* item)
    {
        int index = Find(item);
        if (index != -1 && count > 0)
        {
            if (index != count - 1)
                memcpy(&entries[index], entries + count - 1, sizeof(Entity*));
            --count;
        }
    }
};

extern "C" EntityList g_Active_142337CB0;
extern "C" Registry g_Registry_141F33F50;
extern "C" Slot g_Entities_141F33F58[];
extern "C" byte g_Lock_142133F78[];
extern "C" void* g_Script_14D4D9700;
extern "C" void SoundEvent_14105A1A0(void*, const __m128*, int);
extern "C" u16 SoundHandle_1409520D0(int);
extern "C" void ReleaseSound_140953150(u16, const char*);
extern "C" void StopEffect_140889E80(Entity*);
extern "C" void ClearAttachment_14089E300(Entity*, int, bool);
extern "C" void Cleanup_14061B0F0(Entity*);
extern "C" void SetOwner_14084C870(Entity*, Entity*);
extern "C" void Detach_14084C6E0(Entity*, Entity*);
extern "C" void Finish_1409D9100(Entity*);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

FORCEINLINE void Notify(Entity* entity, void* system, int event)
{
    if (system && entity->source)
    {
        auto source = entity->source;
        __m128 value = _mm_loadu_ps(source->id);
        ++source->refs;
        __m128 id = value;
        SoundEvent_14105A1A0(system, &id, event);
        --source->refs;
    }
}

FORCEINLINE Entity* Resolve(unsigned handle)
{
    int index = 0xFFFF;
    if (handle != ~0u)
        index = u16(handle);
    auto& slot = g_Entities_141F33F58[index];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}
}

// @decomp va=0x140621d70 symbol=ClientSoundMiles_EntityDestroyed status=cleaned name=ClientSoundMiles_EntityDestroyed subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientSoundMiles_EntityDestroyed(Entity* entity)
{
    // The first callback can replace the VM before the final notification.
    if (!entity->dormant && entity->active)
    {
        if (entity->soundFlags & 0x2040)
        {
            Notify(entity, g_Script_14D4D9700, 19);
            Notify(entity, g_Script_14D4D9700, 20);
        }
        else
            Notify(entity, g_Script_14D4D9700, 20);
    }
    u16 sound = SoundHandle_1409520D0(entity->index);
    if (sound)
        ReleaseSound_140953150(sound, "ClientSoundMiles_EntityDestroyed");
    if (entity->effect)
        StopEffect_140889E80(entity);
    if (entity->attachment)
    {
        ClearAttachment_14089E300(entity, 0, true);
        entity->attachment = nullptr;
    }
    entity->vtable->onRemove(entity);
    Cleanup_14061B0F0(entity);
    entity->pending = 0;
    _ReadWriteBarrier();
    unsigned handle = entity->owner;
    if (EntityHandles::IsAssigned(handle) && g_Entities_141F33F58[(u16)handle].serial == handle >> 16 && g_Entities_141F33F58[(u16)handle].entity)
    {
        auto owner = Resolve(entity->owner);
        entity->owner = -1;
        SetOwner_14084C870(entity, owner);
        if (!owner)
            Detach_14084C6E0(nullptr, entity);
        entity->soundFlags &= ~1u;
    }
    if (entity->mask & 16)
        g_Active_142337CB0.FastRemove(entity);

    EnterCriticalSection(g_Lock_142133F78);
    auto& registry = g_Registry_141F33F50;
    if (entity->listed)
    {
        s64 index = registry.Find(entity);
        if (index != -1 && registry.count > 0)
        {
            if (index != registry.count - 1)
                registry.entries[index] = registry.entries[registry.count - 1];
            --registry.count;
        }
    }
    entity->listed = false;
    LeaveCriticalSection(g_Lock_142133F78);
    if (entity->flags & 0x20000)
        Finish_1409D9100(entity);
}
