// Source Engine: Server NPC leechable flag setters with edict state dirty marking.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ServerGlobals
{
    uint8_t pad_0000[0x78];
    int16_t* edictFlags; // 0x78
};

typedef bool (*IsNpcFn)(void* self);

struct ServerLeechEntity
{
    void** vtable;
    uint8_t pad_0008[0x50];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x644e];
    uint32_t m_npcFlags;  // 0x64a8
};
} // namespace

extern "C" ServerGlobals* g_Globals_14D4EC368;
extern "C" void ScriptError_1408DDB70(const char* fmt, ...);

static FORCEINLINE void MarkEdictDirty(ServerLeechEntity* self)
{
    int16_t idx = self->m_edictIndex;
    if (idx != -1)
        _InterlockedOr16(g_Globals_14D4EC368->edictFlags + idx + 32, 0x200);
}

// @decomp va=0x140fa14e0 symbol=Entity_EnableLeech_140FA14E0 status=cleaned name=Entity_EnableLeech subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Entity_EnableLeech_140FA14E0(ServerLeechEntity* self)
{
    if (!reinterpret_cast<IsNpcFn>(self->vtable[0x230 / 8])(self))
    {
        ScriptError_1408DDB70("Only npc's can be leeched");
        return;
    }

    uint32_t oldFlags = self->m_npcFlags;
    uint32_t newFlags = oldFlags | 4u;
    if (oldFlags != newFlags)
    {
        MarkEdictDirty(self);
        self->m_npcFlags = newFlags;
    }
}

// @decomp va=0x140fa1550 symbol=Entity_DisableLeech_140FA1550 status=cleaned name=Entity_DisableLeech subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Entity_DisableLeech_140FA1550(ServerLeechEntity* self)
{
    if (!reinterpret_cast<IsNpcFn>(self->vtable[0x230 / 8])(self))
    {
        ScriptError_1408DDB70("Only npc's can be leeched");
        return;
    }

    uint32_t oldFlags = self->m_npcFlags;
    uint32_t newFlags = oldFlags & ~4u;
    if (oldFlags != newFlags)
    {
        MarkEdictDirty(self);
        self->m_npcFlags = newFlags;
    }
}
