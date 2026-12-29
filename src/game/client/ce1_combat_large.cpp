#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: InitCombatCharacter.
// ---------------------------------------------------------------------------

namespace
{
using Method = void (*)();
struct C_BaseCombatCharacter
{
    Method* vtable;
    byte reserved08[8];
    Method* interfaces[4];
    byte reserved30[0x742 - 0x30];
    u16 index;
    byte reserved744[0x804 - 0x744];
    float distance;
    byte reserved808[0x9e8 - 0x808];
    u64 flags;
    byte reserved9F0[0x1688 - 0x9f0];
    volatile int activeWeapon;
    byte reserved168C[0x16b0 - 0x168c];
    Method* volatile inventory;
    int weapons[18];
    int reserved1700;
    int selected[4];
    byte reserved1714[8];
    bool changing;
    int owner;
    byte reserved1724[12];
    int previous[3];
    byte reserved173C[8];
    u32 pending[3];
    byte state;
    byte mode;
    float times[3];
    byte reserved1760[8];
    int equipment[3];
    int reserved1774;
    int slots[5];
};

struct LODInfo
{
    float distance;
    byte reserved[12];
};
extern "C" LODInfo g_LOD_1643F2B64[];
extern "C" void InitOverlay_1405FCD60(C_BaseCombatCharacter*);
extern "C" Method g_VTable_1413DE0D0[];
extern "C" Method g_VTable_1413DEFC0[];
extern "C" Method g_VTable_1413EA108[];
extern "C" Method g_VTable_1413DD298[];
extern "C" Method g_VTable_1413DDFA0[];
extern "C" Method g_VTable_1413E2988[];
}

// @decomp va=0x140602440 symbol=InitCombatCharacter_140602440 status=cleaned name=InitCombatCharacter subsys=client_entities
extern "C" DECOMP_NOINLINE C_BaseCombatCharacter* InitCombatCharacter_140602440(C_BaseCombatCharacter* self)
{
    InitOverlay_1405FCD60(self);
    self->vtable = g_VTable_1413DE0D0;
    self->interfaces[0] = g_VTable_1413DEFC0;
    self->interfaces[1] = g_VTable_1413EA108;
    self->interfaces[2] = g_VTable_1413DD298;
    self->interfaces[3] = g_VTable_1413DDFA0;
    self->activeWeapon = -1;
    self->inventory = g_VTable_1413E2988;
    self->weapons[0] = -1;
    self->weapons[1] = -1;
    self->weapons[2] = -1;
    self->weapons[3] = -1;
    self->weapons[4] = -1;
    self->weapons[5] = -1;
    self->weapons[6] = -1;
    self->weapons[7] = -1;
    self->weapons[8] = -1;
    self->weapons[9] = -1;
    self->weapons[10] = -1;
    self->weapons[11] = -1;
    self->weapons[12] = -1;
    self->weapons[13] = -1;
    self->weapons[14] = -1;
    self->weapons[15] = -1;
    self->weapons[16] = -1;
    self->weapons[17] = -1;
    self->selected[0] = -1;
    self->selected[1] = -1;
    self->selected[2] = -1;
    self->selected[3] = -1;
    self->owner = -1;
    self->previous[0] = -1;
    self->previous[1] = -1;
    self->previous[2] = -1;
    self->equipment[0] = -1;
    self->equipment[1] = -1;
    self->equipment[2] = -1;
    self->slots[0] = -1;
    self->slots[1] = -1;
    self->slots[2] = -1;
    self->slots[3] = -1;
    self->slots[4] = -1;
    LODInfo& lod = g_LOD_1643F2B64[self->index];
    _ReadWriteBarrier();
    self->pending[0] = UINT32_MAX;
    self->pending[1] = UINT32_MAX;
    self->pending[2] = UINT32_MAX;
    self->state = 1;
    self->mode = 3;
    self->times[0] = -1000.0f;
    self->times[1] = -1000.0f;
    self->times[2] = -1000.0f;
    self->changing = false;
    self->distance = 1000000.0f;
    lod.distance = 1000000.0f;
    self->flags = 1;
    return self;
}





