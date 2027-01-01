#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include <string.h>

namespace
{
struct Entry { void* player; u32 serial; byte pad[20]; };
struct Globals { byte pad[16]; float time; };
struct Slot { byte data[16]; };
struct Parameters { void* source; void* target; int index; };
struct Collision { byte pad[40]; u32 flags; byte type; };
struct Player
{
    void** methods;
    byte pad8[0x38 - 0x8];
    int entityIndex;
    byte pad3c[0x98 - 0x3c];
    u32 flags;
    byte pad9c[0x3dc - 0x9c];
    u32 groundHandle;
    byte pad3e0[0x3ec - 0x3e0];
    u32 state;
    byte pad3f0[0x434 - 0x3f0];
    float scale;
    byte pad438[0x441 - 0x438];
    byte slotActive;
    byte pad442[0x458 - 0x442];
    Collision collision;
    byte pad488[0x742 - 0x488];
    u16 slotIndex;
    byte pad744[0x1680 - 0x744];
    float resetTime;
    byte pad1684[0x1790 - 0x1684];
    u64 state1790;
    byte pad1798[0x1a68 - 0x1798];
    int stance;
    byte pad1a6c[0x1a81 - 0x1a6c];
    bool enabled1a81;
    bool enabled1a82;
    byte pad1a83[0x1bd4 - 0x1a83];
    float time1bd4;
    float time1bd8;
    byte active1bdc;
    byte pad1bdd[0x1be4 - 0x1bdd];
    int count1be4;
    int index1be8;
    byte pad1bec[0x2120 - 0x1bec];
    int playerIndex;
    byte pad2124[0x2624 - 0x2124];
    byte active2624;
    byte pad2625[0x2998 - 0x2625];
    int index2998;
    byte pad299c[0x29a8 - 0x299c];
    int count29a8;
    byte pad29ac[0x2c7c - 0x29ac];
    byte active2c7c;
    byte active2c7d;
    byte active2c7e;
    byte pad2c7f[0x2c8c - 0x2c7f];
    struct { u32 low, high; } state2c8c;
    byte active2c94;
    byte pad2c95[0x3110 - 0x2c95];
    u64 state3110;
    u64 state3118;
    u64 state3120;
    byte pad3128[0x32b0 - 0x3128];
    byte state32b0[35];
    byte pad32d3[0x3a92 - 0x32d3];
    bool localPlayer;
};
extern "C"
{
    extern Entry Entities_141F33F58[];
    extern Globals* Globals_14171F448;
    extern Slot Slots_1643F2B60[];
    extern void* Manager_14D414740;
    void Notify_14068D690(void*, int);
    void ResetHud_14099E3B0();
    void Apply_1407D7180(Parameters*, Player*, Parameters, float, void*);
    void Update_1407F12F0(Collision*);
    void SetSlot_1405C5430(Slot*, int, float, float);
    const float* Mins_14086BC40(Player*);
    const float* Maxs_14086BCA0(Player*);
    void SetBounds_1407EFEA0(Collision*, const float*, const float*);
    void Clear_140868F80(Player*);
}
static FORCEINLINE void Bounds(Player* self, Collision* collision)
{
    auto* mins = Mins_14086BC40(self);
    auto* maxs = Maxs_14086BCA0(self);
    SetBounds_1407EFEA0(collision, mins, maxs);
}
}

// @decomp va=0x14066c6d0 symbol=ResetPlayerState_14066C6D0 status=cleaned name=ResetPlayerState subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetPlayerState_14066C6D0(Player* self)
{
    if (Manager_14D414740)
        Notify_14068D690(Manager_14D414740, self->entityIndex);
    u32 flags = 64;
    self->flags = flags;
    if (self->localPlayer)
    {
        ResetHud_14099E3B0();
        flags = self->flags;
    }
    u32 handle = self->groundHandle;
    void* owner;
    if (IndexOps::ThroughCarry(handle) != ~0u && Entities_141F33F58[u16(handle)].serial == (handle >> 16))
        owner = PointerOps::ThroughSimd(Entities_141F33F58[u16(handle)].player);
    else
        owner = nullptr;
    flags = IndexOps::ThroughCarry(owner ? flags | 1 : flags & ~1u);
    auto state = IndexOps::ThroughSimd(self->state);
    self->flags = flags;
    if ((state & 16) != state)
    {
        auto* methods = self->methods;
        self->state = state & 16;
        reinterpret_cast<void (*)(Player*)>(methods[0x328/8])(self);
    }
    Parameters params;
    params.source = nullptr;
    params.target = PointerOps::ThroughCarry(params.source);
    params.index = -1;
    Apply_1407D7180(&params, self, params, 0.f, nullptr);
    self->playerIndex = self->entityIndex;
    Collision* collision = &self->collision;
    if (collision->type != 11)
    {
        Update_1407F12F0(collision);
        collision->type = 11;
    }
    union { u32 old; unsigned long long flagStorage; };
    old = collision->flags;
    u32 next = old | 16;
    if (next != old)
    {
        old ^= next;
        collision->flags = next;
        if (old & 0x80)
            Update_1407F12F0(collision);
    }
    Globals* globals = Globals_14171F448;
    self->scale = 1.f;
    self->enabled1a81 = true;
    self->enabled1a82 = true;
    self->count1be4 = 0;
    self->index1be8 = -1;
    self->time1bd4 = -3.402823466e+38f;
    self->time1bd8 = -3.402823466e+38f;
    if (self->slotActive)
    {
        auto& slot = Slots_1643F2B60[self->slotIndex];
        float time = globals->time;
        self->slotActive = 0;
        SetSlot_1405C5430(&slot, 0, time, 0.f);
    }
    self->resetTime = globals->time;
    Bounds(self, collision);
    self->stance = 0;
    Bounds(self, collision);
    Clear_140868F80(self);
    self->active2c7c = 0;
    self->active2c7d = 0;
    self->active2c7e = 0;
    self->state2c8c.low = self->state2c8c.high = 0;
    self->active2c94 = 0;
    self->active1bdc = 0;
    self->state1790 = 0;
    memset(self->state32b0, 0, sizeof(self->state32b0));
    memset(&self->active2624, 0, 1);
    memset(&self->index2998, -1, sizeof(int));
    self->count29a8 = 0;
    self->state3110 = 0;
    self->state3118 = 0;
    self->state3120 = 0;
}
