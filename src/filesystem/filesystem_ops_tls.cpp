// @decomp-ltcg
// @decomp-remove-flags /GT
// @decomp-flags /GA /fp:precise /d2SSAOptimizer-
// Source Engine filesystem: CMaterial TLS parameter setters.
#include "tier0/platform.h"

namespace
{
struct MatParam
{
    u16 id;
    u16 offset;
    u8  type;
    u8  flags;
};
static_assert(sizeof(MatParam) == 6, "MatParam size");

struct CommandBuffer
{
    void* reserved;
    u8*   data;
    u32   writeOffset;
};

struct MaterialObj
{
    void*     vtbl;
    u8        pad_08[0x1e];
    u8        flags26;
    u8        pad_27[0x11];
    MatParam* params38;
    u8*       data[2];
    u8        pad_50[0xd4];
    u32       changeCount124;
};

struct CmdSetFloat
{
    void* fn;
    void* mat;
    s16   idx;
    u16   pad12;
    float val;
};
static_assert(sizeof(CmdSetFloat) == 0x18, "CmdSetFloat size");

struct CmdSetPtr
{
    void*       fn;
    void*       mat;
    s16         idx;
    u16         pad12;
    u32         pad14;
    const void* ptr;
};
static_assert(sizeof(CmdSetPtr) == 0x20, "CmdSetPtr size");

using PlaybackFn = void (*)(CommandBuffer*);
} // namespace

static volatile u64 g_matTlsSink;

extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C" {
#pragma comment(linker, "/include:g_MatTlsPrefix_ag_w4e")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_MatTlsPrefix_ag_w4e[0x20] = {};
#pragma comment(linker, "/alternatename:g_MatThreadMode=g_MatTlsModeSlot_ag_w4e")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) s32 g_MatTlsModeSlot_ag_w4e = 0;
extern __declspec(thread) s32 g_MatThreadMode;

void __fastcall sub_1403b0f40(MaterialObj* self, s16 idx, float val);
bool __fastcall sub_1403dd950(MatParam** block, s32 idx, s32 mode, const void* val);
CommandBuffer* __fastcall sub_1403de660(PlaybackFn cb, u32 bytes, u32 alignMask);
void __fastcall sub_1403df1b0(u32 bytes);
void __fastcall sub_1403b1e70(CommandBuffer* buf);
void __fastcall sub_1403b1ed0(CommandBuffer* buf);
void __fastcall sub_1403b205c(MaterialObj* self, s16 idx, const void* ptr);
void __fastcall sub_1403b2068(MaterialObj* self, s16 idx, float val);
}

static DECOMP_NOINLINE void __fastcall sub_1403b1d20(void* /*unused*/, MaterialObj* self, s16 idx, float val)
{
    CommandBuffer* buf = sub_1403de660(sub_1403b1ed0, sizeof(CmdSetFloat), 7);
    CmdSetFloat* cmd = reinterpret_cast<CmdSetFloat*>(buf->data + buf->writeOffset);
    cmd->idx = 0;
    cmd->pad12 = 0;
    cmd->val = 0.0f;
    cmd->fn = reinterpret_cast<void*>(&sub_1403b2068);
    cmd->val = val;
    cmd->mat = self;
    cmd->idx = idx;
    sub_1403df1b0(sizeof(CmdSetFloat));
}

static DECOMP_NOINLINE void __fastcall sub_1403b1c40(void* /*unused*/, MaterialObj* self, s16 idx, const void* ptr)
{
    CommandBuffer* buf = sub_1403de660(sub_1403b1e70, sizeof(CmdSetPtr), 7);
    CmdSetPtr* cmd = reinterpret_cast<CmdSetPtr*>(buf->data + buf->writeOffset);
    cmd->idx = 0;
    cmd->pad12 = 0;
    cmd->pad14 = 0;
    cmd->fn = reinterpret_cast<void*>(&sub_1403b205c);
    cmd->mat = self;
    cmd->idx = idx;
    cmd->ptr = ptr;
    sub_1403df1b0(sizeof(CmdSetPtr));
}

// @decomp va=0x1403b1030 symbol=CMaterial_vfunc_129 status=cleaned name=CMaterial::vfunc_129 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_vfunc_129(MaterialObj* self, s16 idx, float val)
{
    s32 mode = g_MatThreadMode;
    sub_1403b0f40(self, idx, val);
    if (mode != 1)
        sub_1403b1d20(nullptr, self, idx, val);
}

// @decomp va=0x1403b0c10 symbol=CMaterial_vfunc_117 status=cleaned name=CMaterial::vfunc_117 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_vfunc_117(MaterialObj* self, s16 idx, const void* val)
{
    s32 mode = g_MatThreadMode;
    if (!sub_1403dd950(&self->params38, idx, mode, val))
        return;
    if (mode == 1)
    {
        self->changeCount124 += (self->params38[idx].flags & 1);
        return;
    }
    sub_1403b1c40(nullptr, self, idx, val);
}

extern "C" __declspec(dllexport) void __keep_ag_w4e_files_cmat_tls(MaterialObj* m, s16 idx, float f, const void* p)
{
    sub_1403b1d20(nullptr, m, idx, f);
    sub_1403b1c40(nullptr, m, idx, p);
    g_matTlsSink += reinterpret_cast<u64>(m);
}
