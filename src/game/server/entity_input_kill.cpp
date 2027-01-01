#include "tier0/platform.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* pad[19];
        void (*SetOwner)(Entity*, Entity*);
        void* tail[(0x2e8 - 0xa0) / 8];
        bool (*IsPlayer)(Entity*);
    }* methods;
    byte reserved[0x5ee8 - 8];
    u64 userId;
};

struct Engine
{
    struct Methods
    {
        void* pad[0xb8 / 8];
        void (*ExecuteCommand)(Engine*, const char*);
    }* methods;
};
extern "C" Engine* g_EngineServer_14D4EC388;
extern "C" const char* FormatEngineCommand_140E38E30(const char*, ...);
extern "C" void RemoveEntity_140E37010(void*);
}

// @decomp va=0x140cfbb70 symbol=EntityInputKill_140CFBB70 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void EntityInputKill_140CFBB70(Entity* self)
{
    self->methods->SetOwner(self, nullptr);
    if (self->methods->IsPlayer(self))
    {
        if (!self->methods->IsPlayer(self))
            return;
        auto* methods = g_EngineServer_14D4EC388->methods;
        const char* command = FormatEngineCommand_140E38E30("kickid %llu CBaseEntity::InputKill()\n", self->userId);
        return methods->ExecuteCommand(g_EngineServer_14D4EC388, command);
    }
    else
        return RemoveEntity_140E37010(reinterpret_cast<byte*>(self) + 0x40);
}
