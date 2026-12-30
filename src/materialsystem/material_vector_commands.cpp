#include <intrin.h>
// @decomp-ltcg
// @decomp-remove-flags /GT
// @decomp-flags /GA /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct MatParam
{
    u16 id;
    u16 offset;
    u8  type;
    s8  flags;
};

struct CommandBuffer
{
    void* reserved;
    u8*   data;
    u32   writeOffset;
};

struct MaterialObj
{
    void*         vtbl;
    u8            pad_08[0x1e];
    u8            state26;
    u8            pad_27[0x11];
    MatParam* params38;
    u8*           data[2];
    u16           numParams50;
    u8            pad_52[0xd2];
    u32           changeCount124;
};

struct CmdSetVec3
{
    void* fn;
    void* mat;
    union
    {
        struct
        {
            s16   idx;
            u16   pad12;
            float x;
            float y;
            float z;
        };
        struct
        {
            u64 z0;
            u64 z1;
        };
    };
};
static_assert(sizeof(CmdSetVec3) == 0x20, "CmdSetVec3 size");

struct CmdSetVec4
{
    void* fn;
    void* mat;
    union
    {
        struct
        {
            s16   idx;
            u16   pad12;
            float x;
            float y;
            float z;
            float w;
            u32 pad24;
        };
        struct
        {
            u64 z0;
            u64 z1;
            u64 z2;
        };
    };
};
static_assert(sizeof(CmdSetVec4) == 0x28, "CmdSetVec4 size");

using PlaybackFn = void (*)(CommandBuffer*);
} // namespace

extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C" {
#pragma comment(linker, "/include:g_MaterialVectorHeader")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_MaterialVectorHeader[0x20] = {};
#pragma comment(linker, "/alternatename:g_MaterialVectorMode=g_MaterialVectorSlot")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) s32 g_MaterialVectorSlot = 0;
extern __declspec(thread) s32 g_MaterialVectorMode;

CommandBuffer* __fastcall sub_1403de660(PlaybackFn cb, u32 bytes, u32 alignMask);
void __fastcall sub_1403df1b0(u32 bytes);

void sub_1403b1f30(CommandBuffer*);
void sub_1403b1f70(CommandBuffer*);
void sub_1403b1f00(CommandBuffer*);
void sub_1403b2080();
void sub_1403b208c();
void sub_1403b2074();
}

// @decomp va=0x1403b1190 symbol=CMaterial_SetVec3_1403B1190 status=cleaned name=sub_1403b1190 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_SetVec3_1403B1190(MaterialObj* self, s16 idx, float x, float y, float z)
{
    s32 i = idx;
    s32 mode = g_MaterialVectorMode;
    float* dst = reinterpret_cast<float*>(self->data[mode] + self->params38[i].offset);
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(self), &address);
    self = reinterpret_cast<MaterialObj*>(address);
    if (dst[0] == x && dst[1] == y && dst[2] == z)
        return;
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
    if (mode == 1)
    {
        self->changeCount124 += (static_cast<u8>(self->params38[i].flags) & 1);
        return;
    }
    CommandBuffer* buf = sub_1403de660(sub_1403b1f30, sizeof(CmdSetVec3), 7);
    CmdSetVec3* cmd = reinterpret_cast<CmdSetVec3*>(buf->data + buf->writeOffset);
    cmd->z0 = 0;
    cmd->z1 = 0;
    cmd->fn = reinterpret_cast<void*>(&sub_1403b2080);
    cmd->x = x;
    cmd->y = y;
    cmd->z = z;
    cmd->mat = self;
    cmd->idx = idx;
    sub_1403df1b0(sizeof(CmdSetVec3));
}

// @decomp va=0x1403b12b0 symbol=CMaterial_SetVec4_1403B12B0 status=cleaned name=sub_1403b12b0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_SetVec4_1403B12B0(MaterialObj* self, s16 idx, float x, float y, float z, float w)
{
    s32 i = idx;
    s32 mode = g_MaterialVectorMode;
    float* dst = reinterpret_cast<float*>(self->data[mode] + self->params38[i].offset);
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(self), &address);
    self = reinterpret_cast<MaterialObj*>(address);
    if (dst[0] == x && dst[1] == y && dst[2] == z && dst[3] == w)
        return;
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
    dst[3] = w;
    if (mode == 1)
    {
        self->changeCount124 += (static_cast<u8>(self->params38[i].flags) & 1);
        return;
    }
    CommandBuffer* buf = sub_1403de660(sub_1403b1f70, sizeof(CmdSetVec4), 7);
    CmdSetVec4* cmd = reinterpret_cast<CmdSetVec4*>(buf->data + buf->writeOffset);
    cmd->z0 = 0;
    cmd->z1 = 0;
    cmd->z2 = 0;
    cmd->fn = reinterpret_cast<void*>(&sub_1403b208c);
    cmd->x = x;
    cmd->y = y;
    cmd->z = z;
    cmd->w = w;
    cmd->mat = self;
    cmd->idx = idx;
    sub_1403df1b0(sizeof(CmdSetVec4));
}

// @decomp va=0x1403b1520 symbol=CMaterial_SetVec4_1403B1520 status=cleaned name=CMaterial_SetVec4 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_SetVec4_1403B1520(MaterialObj* self, s16 idx, const float* vec)
{
    const float w = vec[3];
    const float z = vec[2];
    const float y = vec[1];
    const float x = vec[0];
    const s32 mode = g_MaterialVectorMode;
    unsigned iBits;
    _addcarry_u32(0, idx, 0, &iBits);
    s32 i = static_cast<s32>(iBits);
    float* dst = reinterpret_cast<float*>(self->data[mode] + self->params38[i].offset);
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(self), &address);
    self = reinterpret_cast<MaterialObj*>(address);
    if (dst[0] == x && dst[1] == y && dst[2] == z && dst[3] == w)
        return;
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
    dst[3] = w;
    if (mode == 1)
    {
        self->changeCount124 += (static_cast<u8>(self->params38[i].flags) & 1);
        return;
    }
    CommandBuffer* buf = sub_1403de660(sub_1403b1f70, sizeof(CmdSetVec4), 7);
    CmdSetVec4* cmd = reinterpret_cast<CmdSetVec4*>(buf->data + buf->writeOffset);
    cmd->z0 = 0;
    cmd->z1 = 0;
    cmd->z2 = 0;
    cmd->fn = reinterpret_cast<void*>(&sub_1403b208c);
    cmd->x = x;
    cmd->y = y;
    cmd->z = z;
    cmd->w = w;
    cmd->mat = self;
    cmd->idx = idx;
    sub_1403df1b0(sizeof(CmdSetVec4));
}
