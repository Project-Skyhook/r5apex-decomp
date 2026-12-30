#include "tier0/platform.h"

namespace
{
struct SendProp
{
    u8 pad0[0x30];
    const char* name;   // 0x30
    u8 pad38[0x08];
    const char* dtName; // 0x40
    u8 pad48[0x10];
    u32 flags;          // 0x58
    u8 pad5c[0x14];
    struct SendTable* dataTable; // 0x70
    u8 pad78[0x10];
};
static_assert(sizeof(SendProp) == 0x88, "SendProp");

struct SendTable
{
    SendProp* props; // 0x00
    s32 numProps;        // 0x08
};

struct ExcludeProp
{
    const char* propName;
    const char* dtName;
    s32 flags;
    s32 pad14;
};
static_assert(sizeof(ExcludeProp) == 0x18, "ExcludeProp");
}

extern "C" void Error_140464C60(const char* fmt, ...);

// @decomp va=0x140214840 symbol=SendTable_GetPropsExcluded_140214840 status=cleaned name=SendTable_GetPropsExcluded subsys=engine_core
extern "C" DECOMP_NOINLINE void SendTable_GetPropsExcluded_140214840(
    SendTable* table, ExcludeProp* out, s32* outCount, s32 maxCount)
{
    for (s32 i = 0; i < table->numProps; ++i)
    {
        SendProp* prop = &table->props[i];
        if (static_cast<u8>(prop->flags >> 6) & 1)
        {
            const char* name = prop->name;
            if (!name)
                Error_140464C60("Found an exclude prop missing a name.");
            if (*outCount >= maxCount)
                Error_140464C60("SendTable_GetPropsExcluded: Overflowed max exclude props with %s.", name);
            s32 idx = *outCount;
            out[idx].propName = name;
            out[idx].dtName = prop->dtName;
            *outCount = idx + 1;
            out[idx].flags = 0;
        }
        else if (prop->dataTable)
        {
            SendTable_GetPropsExcluded_140214840(prop->dataTable, out, outCount, maxCount);
        }
    }
}
