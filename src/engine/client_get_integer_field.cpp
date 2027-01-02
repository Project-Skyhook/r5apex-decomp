#include <string.h>
#include "tier0/platform.h"

namespace
{
struct ClientSlots
{
    struct Methods
    {
        void* pad[5];
        int (*current)(ClientSlots*);
    }* methods;
};

struct ClientField
{
    struct Info
    {
        char pad[8];
        int type;
    }* info;
    size_t offset;
    char pad[16];
};

static_assert(sizeof(ClientField) == 32, "Field descriptor stride");

struct ClientValues
{
    byte bytes[0x34a28];
};

extern "C" ClientSlots g_ClientSlots_14180A080;
extern "C" ClientValues g_Values_14180A3D8[];
extern "C" ClientField g_Fields_1635172E8[];
}

// @decomp va=0x1401ffa50 symbol=EngineClient_GetIntegerField_1401FFA50 status=cleaned name=CEngineClient::vfunc_353 subsys=engine_core
extern "C" DECOMP_NOINLINE bool EngineClient_GetIntegerField_1401FFA50(void*, int slot, size_t index, int* result)
{
    const auto& values = slot == -1
        ? g_Values_14180A3D8[g_ClientSlots_14180A080.methods->current(&g_ClientSlots_14180A080)]
        : g_Values_14180A3D8[slot];
    const auto& field = g_Fields_1635172E8[index];
    int type = field.info->type;
    size_t offset = field.offset;
    const byte* base = values.bytes;
    switch (type)
    {
    case 0:
        *result = base[offset] != 0;
        return true;
    case 1:
        memcpy(result, base + offset, sizeof(*result));
        return true;
    case 2:
    case 3:
        return false;
    case 4:
        *result = base[offset];
        return true;
    default:
        return false;
    }
}
