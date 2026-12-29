// Rendering: clears shader handle usage flags across the global table.
#include "tier0/platform.h"

namespace
{
struct ShaderHandle
{
    byte reserved[0x12];
    u16 usage;
    byte links[6];
    u16 next;
    byte padding[4];
};

struct ShaderHandleTable
{
    ShaderHandle** pages;
    u32 capacity;
    u32 meta;
    u16 head;
    byte padding[0x16];

    FORCEINLINE ShaderHandle& Get(u32 handle) const
    {
        const u32 bits = meta;
        const int shift = s32(bits) >> 27;
        const s64 mask = static_cast<s64>(static_cast<s32>(bits << 5)) >> 5;
        return pages[size_t(handle) >> shift][handle & mask];
    }

    FORCEINLINE void ClearUsage()
    {
        for (u32 i = head; i != 0xffff; i = Get(i).next)
            Get(i).usage = 0;
    }
};
static_assert(sizeof(ShaderHandleTable) == 0x28, "Shader handle table size");
extern "C" ShaderHandleTable g_ShaderHandles_163F15200;
extern "C" ShaderHandleTable g_ShaderHandles_163F15228;
extern "C" ShaderHandleTable g_ShaderHandles_163F15250;
extern "C" ShaderHandleTable g_ShaderHandles_163F15278;
extern "C" ShaderHandleTable g_ShaderHandles_163F152A0;
extern "C" ShaderHandleTable g_ShaderHandles_163F152C8;
}

// @decomp va=0x1404180c0 symbol=ClearShaderHandleUsage_1404180C0 status=cleaned name=ClearShaderHandleUsage subsys=rendering
extern "C" DECOMP_NOINLINE void ClearShaderHandleUsage_1404180C0()
{
    g_ShaderHandles_163F15200.ClearUsage();
    g_ShaderHandles_163F15228.ClearUsage();
    g_ShaderHandles_163F15250.ClearUsage();
    g_ShaderHandles_163F15278.ClearUsage();
    g_ShaderHandles_163F152A0.ClearUsage();
    g_ShaderHandles_163F152C8.ClearUsage();
}
