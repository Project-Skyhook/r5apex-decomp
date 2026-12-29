// @decomp-ltcg
// @decomp-remove-flags /GT
// @decomp-flags /GA /fp:precise /d2SSAOptimizer-
// Source Engine filesystem: CMaterial TLS parameter setters.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct MatParam
{
    u16 id;
    u16 offset;
    u8  type;
    s8  flags;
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
    u8        pad_08[0x30];
    MatParam* params38;
    u8*       data[2];
    u8        pad_50[0xd4];
    u32       changeCount124;
};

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

struct CmdSetInt
{
    void* fn;
    void* mat;
    s16   idx;
    u16   pad12;
    s32   val;
};
static_assert(sizeof(CmdSetInt) == 0x18, "CmdSetInt size");

struct CmdSetFloat
{
    void* fn;
    void* mat;
    s16   idx;
    u16   pad12;
    float val;
};
static_assert(sizeof(CmdSetFloat) == 0x18, "CmdSetFloat size");

using PlaybackFn = void (*)(CommandBuffer*);
} // namespace

extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C" {
#pragma comment(linker, "/include:g_MatTlsPrefix_ag_w4j")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_MatTlsPrefix_ag_w4j[0x20] = {};
#pragma comment(linker, "/alternatename:g_MatThreadMode_w4j=g_MatTlsModeSlot_ag_w4j")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) s32 g_MatTlsModeSlot_ag_w4j = 0;
extern __declspec(thread) s32 g_MatThreadMode_w4j;

bool __fastcall sub_1403dd950(MatParam** block, s32 idx, s32 mode, const void* val);
CommandBuffer* __fastcall sub_1403de660(PlaybackFn cb, u32 bytes, u32 alignMask);
void __fastcall sub_1403df1b0(u32 bytes);
void __fastcall sub_1403b1e70(CommandBuffer* buf);
void __fastcall sub_1403b1ea0(CommandBuffer* buf);
void __fastcall sub_1403b1ed0(CommandBuffer* buf);
void __fastcall sub_1403b205c(void);
void __fastcall sub_1403b2068(void);
void __fastcall sub_1403b2098(void);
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

static DECOMP_NOINLINE void __fastcall sub_1403b1cb0(void* /*unused*/, MaterialObj* self, s16 idx, s32 val)
{
    CommandBuffer* buf = sub_1403de660(sub_1403b1ea0, sizeof(CmdSetInt), 7);
    CmdSetInt* cmd = reinterpret_cast<CmdSetInt*>(buf->data + buf->writeOffset);
    cmd->idx = 0;
    cmd->pad12 = 0;
    cmd->val = 0;
    cmd->fn = reinterpret_cast<void*>(&sub_1403b2098);
    cmd->val = val;
    cmd->mat = self;
    cmd->idx = idx;
    sub_1403df1b0(sizeof(CmdSetInt));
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

static inline void ClearUndefinedFlag_w4j(s8* flags)
{
    if (*flags < 0)
    {
        uintptr_t addr = reinterpret_cast<uintptr_t>(flags);
        uintptr_t off = addr & 3;
        volatile long* word = reinterpret_cast<volatile long*>(addr - off);
        u8 shift = static_cast<u8>(off) * 8;
        long bit = 0x80L << shift;
        long oldVal;
        do {
            oldVal = *word;
        } while (_InterlockedCompareExchange(word, oldVal & ~bit, oldVal) != oldVal);
    }
}

static inline void CMaterial_SetPtrInner_w4j(MaterialObj* self, s16 idx, const void* val)
{
    s32 mode = g_MatThreadMode_w4j;
    if (!sub_1403dd950(&self->params38, idx, mode, val))
        return;
    if (mode == 1)
    {
        self->changeCount124 += (static_cast<u8>(self->params38[idx].flags) & 1);
        return;
    }
    sub_1403b1c40(nullptr, self, idx, val);
}

static inline void CMaterial_SetIntInner_w4j(MaterialObj* self, s16 idx, s32 val)
{
    s32 i = idx;
    s32 mode = g_MatThreadMode_w4j;
    MatParam* p = &self->params38[i];
    u8* dst = self->data[mode] + p->offset;
    if (p->type == 1)
    {
        float f = static_cast<float>(val);
        if (*reinterpret_cast<float*>(dst) == f)
            return;
        *reinterpret_cast<float*>(dst) = f;
    }
    else
    {
        if (*reinterpret_cast<s32*>(dst) == val)
            return;
        *reinterpret_cast<s32*>(dst) = val;
        ClearUndefinedFlag_w4j(&p->flags);
    }
    if (mode == 1)
        self->changeCount124 += (static_cast<u8>(self->params38[i].flags) & 1);
    else
        sub_1403b1cb0(nullptr, self, idx, val);
}

// @decomp va=0x1403b0cb0 symbol=CMaterial_vfunc_127 status=cleaned name=CMaterial::vfunc_127 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_vfunc_127(MaterialObj* self, s16 idx, const void* val)
{
    s32 mode = g_MatThreadMode_w4j;
    CMaterial_SetPtrInner_w4j(self, idx, val);
    if (mode != 1)
        sub_1403b1c40(nullptr, self, idx, val);
}

// @decomp va=0x1403b0e40 symbol=CMaterial_vfunc_128 status=cleaned name=CMaterial::vfunc_128 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_vfunc_128(MaterialObj* self, s16 idx, s32 val)
{
    s32 mode = g_MatThreadMode_w4j;
    CMaterial_SetIntInner_w4j(self, idx, val);
    if (mode != 1)
        sub_1403b1cb0(nullptr, self, idx, val);
}

// @decomp va=0x1403b0f40 symbol=CMaterial_vfunc_119 status=cleaned name=CMaterial::vfunc_119 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_vfunc_119(MaterialObj* self, s16 idx, float val)
{
    s32 i = idx;
    s32 mode = g_MatThreadMode_w4j;
    MatParam* p = &self->params38[i];
    u8* dst = self->data[mode] + p->offset;
    if (p->type == 0)
    {
        if (p->flags < 0)
        {
            p->type = 1;
            uintptr_t addr = reinterpret_cast<uintptr_t>(&p->flags);
            uintptr_t off = addr & 3;
            volatile long* word = reinterpret_cast<volatile long*>(addr - off);
            u8 shift = static_cast<u8>(off) * 8;
            long bit = 0x80L << shift;
            long oldVal;
            do {
                oldVal = *word;
            } while (_InterlockedCompareExchange(word, oldVal & ~bit, oldVal) != oldVal);
            *reinterpret_cast<float*>(dst) = val;
        }
        else
        {
            s32 iv = static_cast<s32>(val);
            if (*reinterpret_cast<s32*>(dst) == iv)
                return;
            *reinterpret_cast<s32*>(dst) = iv;
        }
    }
    else
    {
        if (*reinterpret_cast<float*>(dst) == val)
            return;
        *reinterpret_cast<float*>(dst) = val;
    }
    if (mode == 1)
        self->changeCount124 += (static_cast<u8>(self->params38[idx].flags) & mode);
    else
        sub_1403b1d20(nullptr, self, idx, val);
}

static volatile u64 g_matTlsSink_w4j;
extern "C" __declspec(dllexport) void __keep_ag_w4j_mat_tls(MaterialObj* m, s16 idx, float f, s32 i, const void* p)
{
    sub_1403b1d20(nullptr, m, idx, f);
    sub_1403b1cb0(nullptr, m, idx, i);
    sub_1403b1c40(nullptr, m, idx, p);
    g_matTlsSink_w4j += reinterpret_cast<u64>(m);
}
