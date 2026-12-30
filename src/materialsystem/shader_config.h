#pragma once
#include "tier0/platform.h"

namespace ShaderConfig
{
struct ShaderCfg
{
    u32* pFlags;
    u8 pad08[4];
    u8 idx;
};

struct ShaderObj
{
    u8 pad00[4];
    u32 dynamicState;
    u64 flags;
    u8 pad10[0x68];
    void* state;
};

struct ShaderParams
{
    u8 pad00[0x24];
    u16 stateFlags;
    u8 pad26[0x12];
    u64 vertexFormat;
    const char* psName;
    const char* vsName;
    const char* gsName;
    u8 pad58[0x18];
    u32 extra70;
    u32 extra74;
};
}
