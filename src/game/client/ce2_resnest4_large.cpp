#include "tier0/platform.h"
#include <new>

// ---------------------------------------------------------------------------
// Source Engine client entities: InitPlayerResource.
// ---------------------------------------------------------------------------

namespace
{
struct Color
{
    unsigned rgba;
    Color() : rgba(0) {}
};
struct PlayerResource
{
    void* table;
    void* reserved;
    void* interfaces[4];
    byte base[0xa00 - 0x30];
    const char* names[129];
    const char* aliases[129];
    Color colors[128];
    byte state[0x1c38];
};
struct Localizer
{
    struct Methods
    {
        void* slots[323];
        void (*Localize)(Localizer*, const char*, int, int, char*, int, void*);
    }* methods;
};
extern "C" PlayerResource* g_PlayerResource_14D414740;
extern "C" Localizer* g_Localizer_14D415040;
extern "C" char g_DefaultName_1696CCE50[256];
extern "C" void InitBase_1406161B0(PlayerResource*);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* g_Table_1413E3980[];
extern "C" void* g_Table_1413D27C0[];
extern "C" void* g_Table_1413DD4D8[];
extern "C" void* g_Table_1413D7950[];
extern "C" void* g_Table_1413D84E0[];
}

// @decomp va=0x14068d1a0 symbol=InitPlayerResource_14068D1A0 status=cleaned name=InitPlayerResource subsys=client_entities
extern "C" DECOMP_NOINLINE PlayerResource* InitPlayerResource_14068D1A0(PlayerResource* self)
{
    InitBase_1406161B0(self);
    new (self->colors) Color[128];
    self->table = g_Table_1413E3980;
    self->interfaces[0] = g_Table_1413D27C0;
    self->interfaces[1] = g_Table_1413DD4D8;
    self->interfaces[2] = g_Table_1413D7950;
    self->interfaces[3] = g_Table_1413D84E0;
    for (int i = 0; i < 129; ++i)
    {
        if (!g_DefaultName_1696CCE50[0])
            g_Localizer_14D415040->methods->Localize(g_Localizer_14D415040, "#UNCONNECTED_PLAYER_NAME",
                0, 0, g_DefaultName_1696CCE50, 256, nullptr);
        self->names[i] = g_DefaultName_1696CCE50;
    }
    Clear_14119FFD0(self->state, 0, sizeof(self->state));
    Color defaultColor;
    defaultColor.rgba = 0xffcccccc;
    Color value;
    value.rgba = *reinterpret_cast<volatile unsigned*>(&defaultColor);
    for (int team = 0; team < 2; ++team)
        for (int i = 0; i < 64; ++i)
            self->colors[team * 64 + i] = value;
    g_PlayerResource_14D414740 = self;
    return self;
}
