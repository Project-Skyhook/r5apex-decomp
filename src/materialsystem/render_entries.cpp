#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct RenderEntry { byte data[32]; };
struct RenderGroup { byte data[80]; };
struct RenderSnapshot
{
    u32 fields[4];
    u8 flags;
    byte pad11[3];
    u32 parameters[2];
    Vector axes[3];
};
static_assert(sizeof(RenderSnapshot) == 64, "RenderSnapshot");

struct RenderObject
{
    byte pad00[0xc4];
    u32 parameters[2];
    u32 fieldCC, fieldD0, fieldD4;
    byte padD8[4];
    u32 fieldDC;
    u8 flags;
    byte padE1[15];
    Vector x;
    byte padFC[4];
    Vector y;
    byte pad10C[4];
    Vector z;
    byte pad11C[20];
    u32 index;
    int handle;
};
static_assert(offsetof(RenderObject, handle) == 0x134, "RenderObject handle");

extern "C" u8 Enabled_1671FB7E4;
extern "C" RenderEntry g_RenderEntries_1671CAAA0[2][2000];
extern "C" RenderGroup g_RenderGroups_1671E9EA0[2][250];
extern "C" RenderSnapshot g_RenderSnapshots_1671F3AE0[2][250];
}

// @decomp va=0x1403f9a40 symbol=GetRenderEntry_1403F9A40 status=cleaned name=GetRenderEntry subsys=rendering
extern "C" DECOMP_NOINLINE RenderEntry* GetRenderEntry_1403F9A40(s16 index)
{
    if (index != -1)
        return &g_RenderEntries_1671CAAA0[Enabled_1671FB7E4][index];
    return nullptr;
}

// @decomp va=0x1403f9a70 symbol=GetRenderGroup_1403F9A70 status=cleaned name=GetRenderGroup subsys=rendering
extern "C" DECOMP_NOINLINE RenderGroup* GetRenderGroup_1403F9A70(s16 handle, u8 index)
{
    if (handle != -1)
        return &g_RenderGroups_1671E9EA0[Enabled_1671FB7E4][index];
    return nullptr;
}

// @decomp va=0x1403f9aa0 symbol=UpdateRenderSnapshot_1403F9AA0 status=cleaned name=UpdateRenderSnapshot subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateRenderSnapshot_1403F9AA0(const RenderObject* source)
{
    if (source->handle == -1)
        return;
    RenderSnapshot& dst = g_RenderSnapshots_1671F3AE0[Enabled_1671FB7E4][source->index];
    dst.fields[1] = source->fieldD4;
    dst.fields[0] = source->fieldD0;
    dst.fields[2] = source->fieldCC;
    dst.fields[3] = source->fieldDC;
    dst.flags = source->flags;
    dst.parameters[0] = source->parameters[0];
    dst.parameters[1] = source->parameters[1];
    dst.axes[0] = source->x;
    dst.axes[1] = source->y;
    dst.axes[2] = source->z;
}
