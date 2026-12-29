// Source Engine: Copies appearance fields onto a weapon first-person proxy entity.
#include "tier0/platform.h"

namespace
{
struct Slot
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};

extern "C" Slot g_Entities_141F33F58[];

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle != ~0u)
    {
        auto& slot = g_Entities_141F33F58[handle & 0xFFFF];
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}

struct Appearance
{
    byte pad[0x3E8];
    int mode;
    byte pad2[0xE48 - 0x3EC];
    int model;
    unsigned short skin;
    byte pad3[6];
    int camo;
    byte pad4[0x1330 - 0xE58];
    unsigned owner;
};
struct CamoTable { byte pad[0x10]; int count; };
extern "C" CamoTable* g_Camos_14D40B2C0;
extern "C" void Reset_140898F30(byte*);
extern "C" void SetModel_1405F9DE0(Appearance*, int);
extern "C" void UpdateSkin_14061A4D0(Appearance*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

// @decomp va=0x1409caa00 symbol=Proxy_CopyAppearance_1409CAA00 status=cleaned name=Proxy_CopyAppearance subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Proxy_CopyAppearance_1409CAA00(Appearance* self)
{
    if (self->mode != 1)
    {
        self->mode = 1;
        Reset_140898F30(reinterpret_cast<byte*>(self) + 0xBC0);
    }

    auto source = reinterpret_cast<Appearance*>(Resolve(self->owner));
    using Query = bool (*)(Appearance*);
    if (source && (*reinterpret_cast<Query**>(source))[0x4B8 / 8](source))
    {
        SetModel_1405F9DE0(self, source->model);
        if (self->skin != source->skin)
        {
            self->skin = source->skin;
            UpdateSkin_14061A4D0(self);
        }
        int camo = source->camo;
        if (camo >= -1 && camo < g_Camos_14D40B2C0->count)
            self->camo = camo;
        else
            ScriptError_1408DDB70("Tried to set camo out of valid range\n");
    }
    using Update = void (*)(Appearance*);
    (*reinterpret_cast<Update**>(self))[0x328 / 8](self);
}
