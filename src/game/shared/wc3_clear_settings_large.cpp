// Source Engine game/shared: ClearWeaponSettings implementation.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* pad[2];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct Entry
{
    byte pad[0x1e08];
    void* settings;
};

struct SettingsList
{
    Entry* data;
    byte pad[16];
    int count;
};
extern "C" Allocator g_Allocator_141F105C0;
extern "C" void DestroySettings_140473210(void*);
}

// @decomp va=0x140fe3dc0 symbol=ClearWeaponSettings_140FE3DC0 status=cleaned name=ClearWeaponSettings subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClearWeaponSettings_140FE3DC0(SettingsList* list)
{
    for (int i = list->count - 1; i >= 0; --i)
    {
        Entry& entry = list->data[i];
        void* settings = entry.settings;
        if (settings)
        {
            DestroySettings_140473210(settings);
            g_Allocator_141F105C0.methods->Free(&g_Allocator_141F105C0, settings);
            entry.settings = nullptr;
        }
    }
    list->count = 0;
}
