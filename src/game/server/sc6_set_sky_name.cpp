// @decomp-flags /GA
// @decomp-remove-flags /GT
// Update sv_skyname ConVarRef from entity string field at offset +0xB10.
#include "tier0/platform.h"

namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    struct Methods
    {
        void* slots[3];
        void (*SetValue)(IConVar*, const char*);
    }* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x20];
    f32 number;
    s32 value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Global_14D40B348;
extern "C" ConVar g_Global_141F0A360;
extern "C" bool g_Global_1427D7D3F;
extern "C" const char g_Global_141324120[];

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Global_14D40B348
            ? g_Global_14D40B348->methods[16](g_Global_14D40B348, name)
            : &g_Global_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_Global_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_Global_141F0A360) && (g_Global_14D40B348 || g_Global_1427D7D3F))
            g_Global_1427D7D3F = false;
    }
};

struct SkyEntity
{
    u8 pad00[0xB10];
    const char* skyName;
};
}

// @decomp va=0x140e06310 symbol=SetSkyName_140E06310 status=cleaned name=sub_140e06310 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetSkyName_140E06310(SkyEntity* ent)
{
    static ConVarRef sv_skyname("sv_skyname");
    if (sv_skyname.object != static_cast<IConVar*>(&g_Global_141F0A360))
        sv_skyname.object->methods->SetValue(sv_skyname.object, ent->skyName ? ent->skyName : g_Global_141324120);
}
