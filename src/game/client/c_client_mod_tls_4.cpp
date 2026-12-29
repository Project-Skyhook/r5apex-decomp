// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier0/platform.h"

// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}


namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x20];
    float number;
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

struct Plane
{
    float height;
    unsigned short flags[2];
};
struct Water
{
    char pad[0x50988];
    void* data;
    unsigned long long reserved;
    float sign, distance;
    int index;
    unsigned short flags;
    unsigned char side;
};
extern "C" Plane* g_Planes_1693B4C38;
extern "C" void** g_Data_1693B4C30;
extern "C" ConVar *g_Disable_1423305E8, *g_Force_142330688, *g_Reflect_142330868, *g_Extra_142330A48;
}

// @decomp va=0x140917b00 symbol=WaterSetup_140917B00 status=cleaned name=SetupWaterPlane subsys=client_entities
extern "C" __declspec(noinline) void WaterSetup_140917B00(Water* self)
{
    Plane& plane = g_Planes_1693B4C38[self->index];
    self->flags = plane.flags[self->side];
    self->data = g_Data_1693B4C30[self->index * 2 + self->side];
    self->sign = self->side ? -1.0f : 1.0f;
    self->reserved = 0;
    self->distance = (plane.height + 2.0f) * self->sign;
    static ConVarRef refract("r_WaterDrawRefraction");
    bool disabled = g_Disable_1423305E8->value || (self->flags & 64) || !refract.variable->value;
    bool force = !disabled && (g_Force_142330688->value || (self->flags & 128));
    bool extra = g_Extra_142330A48->value != 0;
    if (disabled)
    {
        self->flags = 32;
        return;
    }
    if (force)
        self->flags |= 3;
    if (!refract.variable->value)
        self->flags &= ~1;
    if (!g_Reflect_142330868->value)
        self->flags &= ~2;
    if (extra)
        self->flags |= 4;
    self->flags &= ~2;
}

