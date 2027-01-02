#include "tier0/platform.h"
#include <cstring>

namespace {
struct Owner { byte pad[0x2240]; byte* records; };
struct SubState { byte pad[0x1760]; bool hidden; };
struct GameEntity {
    struct Methods {
        void* pad[0x4b8/8];
        bool (*Flag4B8)(GameEntity*);
        void* pad4C0[9];
        bool (*Flag508)(GameEntity*);
        void* pad510[3];
        bool (*Flag528)(GameEntity*);
        void* pad530[3];
        SubState* (*GetSub548)(GameEntity*);
        Owner* (*GetOwner550)(GameEntity*);
        void* pad558[8];
        bool (*Flag598)(GameEntity*);
    }* methods;
    byte pad[0x1304-8];
    u32 flags;
    byte pad1308[0x134d-0x1308];
    bool disabled;
    byte pad134e[10];
    void* record;
    byte pad1360[0x1a34-0x1360];
    int index;
};

extern "C" int g_nOffset_142388320;
extern "C" byte* g_pTable_16570C5C0;

static FORCEINLINE void* GetRecord(GameEntity* self)
{
    void* result;
    if (self->methods->Flag4B8(self))
    {
        Owner* owner = self->methods->GetOwner550(self);
        std::memcpy(&result, owner->records + g_nOffset_142388320 + 0x18, sizeof(result));
    }
    else if (self->methods->Flag598(self))
        std::memcpy(&result, g_pTable_16570C5C0 + s64(self->index) * 0x1ac8 + 0xba0, sizeof(result));
    else if (self->methods->Flag508(self))
        result = self->record;
    else
        return nullptr;
    return result;
}
}
// @decomp va=0x14096e6b0 symbol=HudEntityVisible_14096E6B0 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudEntityVisible_14096E6B0(GameEntity* self)
{
    if (!GetRecord(self))
        return false;
    bool special = self->methods->Flag528(self);
    bool active = self->methods->Flag508(self);
    if (!special)
    {
        if (active && !self->disabled && !(byte(self->flags >> 1) & 1))
            goto visible;
        return false;
    }
    if (self->methods->GetSub548(self)->hidden)
        return false;
visible:
    return true;
}
