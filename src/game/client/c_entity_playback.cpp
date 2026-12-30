// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>

namespace ClientPlayback
{
struct Source
{
    byte data[0xa00];
    u32 asset, owner;
    float time;
    u32 player;
    bool start, started;
    void* playback;
};
struct Entity { byte data[0x38]; int index; };
struct Slot { Entity* entity; u32 serial; byte data[20]; };
struct Engine
{
    struct Methods
    {
        void* slots[253];
        bool (*IsPlayback)(Engine*);
    }* methods;
};
struct Assets
{
    struct Methods
    {
        void* slots[13];
        bool (*Get)(Assets*, u32, void**);
    }* methods;
};
union Handle { u32 value; struct { u16 index, serial; }; };
struct Globals { byte pad[16]; float time; };
struct Setting { byte pad[0x68]; float value; };
extern "C"
{
    extern Slot g_Entities_141F33F58[];
    extern Handle g_LocalPlayer_14172E9CC;
    extern Engine* g_Engine_14D415040;
    extern Assets* g_Assets_14D415038;
    extern int g_Mode_1655B9644, g_Index_1655B9660, g_Flags_1655B9648;
    extern float g_Offset_1655B9650;
    extern Globals* g_Globals_14171F448;
    extern Setting* g_Threshold_1422D8208;
    void SetAsset_14095B420(void*);
    void* Create_140956660(int);
    void Start_14095B860(void*);
}

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    return g_Entities_141F33F58[handle & 0xffffu].serial == (handle >> 16)
        ? g_Entities_141F33F58[handle & 0xffffu].entity : nullptr;
}

static FORCEINLINE Entity* LocalPlayer()
{
    if (g_LocalPlayer_14172E9CC.value == ~0u)
        return nullptr;
    auto& slot = g_Entities_141F33F58[g_LocalPlayer_14172E9CC.value & 0xffffu];
    return slot.serial == g_LocalPlayer_14172E9CC.serial ? slot.entity : nullptr;
}

// @decomp va=0x1406cab90 symbol=CreatePlayback_1406CAB90 status=cleaned name=CreatePlayback subsys=client_entities
extern "C" DECOMP_NOINLINE void CreatePlayback_1406CAB90(Source* self)
{
    if (!g_Engine_14D415040->methods->IsPlayback(g_Engine_14D415040))
    {
        if (Resolve(self->player) == LocalPlayer())
            return;
    }
    void* asset = nullptr;
    if (!g_Assets_14D415038->methods->Get(g_Assets_14D415038, self->asset, &asset))
        return;
    Entity* owner = Resolve(self->owner);
    if (!owner)
        return;
    g_Mode_1655B9644 = 3;
    g_Index_1655B9660 = owner->index;
    SetAsset_14095B420(asset);
    g_Flags_1655B9648 = 0x10;
    float offset = g_Globals_14171F448->time - self->time;
    if (float(fabs(double(offset))) > g_Threshold_1422D8208->value)
        g_Offset_1655B9650 = offset;
    self->playback = Create_140956660(1);
    if (self->start)
    {
        Start_14095B860(self->playback);
        self->started = true;
    }
}
}
