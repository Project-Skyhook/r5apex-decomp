// @decomp-ltcg
// @decomp-remove-flags /GT
// @decomp-flags /GA /fp:precise /d2SSAOptimizer-
// Material parameter setters and queued updates.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include <cstddef>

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
#pragma comment(linker, "/include:g_MatTlsPrefix")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_MatTlsPrefix[0x20] = {};
#pragma comment(linker, "/alternatename:g_MaterialMode=g_MatTlsModeSlot")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) s32 g_MatTlsModeSlot = 0;
extern __declspec(thread) s32 g_MaterialMode;

bool __fastcall ChangePointer_1403DD950(MatParam** block, s32 idx, s32 mode, const void* val);
CommandBuffer* __fastcall Reserve_1403DE660(PlaybackFn cb, u32 bytes, u32 alignMask);
void __fastcall Commit_1403DF1B0(u32 bytes);
void __fastcall PlaybackPointer_1403B1E70(CommandBuffer* buf);
void __fastcall PlaybackInt_1403B1EA0(CommandBuffer* buf);
void __fastcall PlaybackFloat_1403B1ED0(CommandBuffer* buf);
void __fastcall DispatchPointer_1403B205C(void);
void __fastcall DispatchFloat_1403B2068(void);
void __fastcall DispatchInt_1403B2030(void);
}

static DECOMP_NOINLINE void __fastcall QueuePointer_1403B1C40(void* /*unused*/, MaterialObj* self, s16 idx, const void* ptr)
{
    CommandBuffer* buf = Reserve_1403DE660(PlaybackPointer_1403B1E70, sizeof(CmdSetPtr), 7);
    CmdSetPtr* cmd = reinterpret_cast<CmdSetPtr*>(buf->data + buf->writeOffset);
    std::memset(reinterpret_cast<u8*>(cmd) + offsetof(CmdSetPtr, idx), 0, sizeof(u64));
    cmd->fn = reinterpret_cast<void*>(&DispatchPointer_1403B205C);
    cmd->mat = self;
    cmd->idx = idx;
    cmd->ptr = ptr;
    Commit_1403DF1B0(sizeof(CmdSetPtr));
}

static DECOMP_NOINLINE void __fastcall QueueInt_1403B1CB0(void* /*unused*/, MaterialObj* self, s16 idx, s32 val)
{
    CommandBuffer* buf = Reserve_1403DE660(PlaybackInt_1403B1EA0, sizeof(CmdSetInt), 7);
    CmdSetInt* cmd = reinterpret_cast<CmdSetInt*>(buf->data + buf->writeOffset);
    std::memset(reinterpret_cast<u8*>(cmd) + offsetof(CmdSetInt, idx), 0, sizeof(u64));
    cmd->fn = reinterpret_cast<void*>(&DispatchInt_1403B2030);
    cmd->mat = self;
    cmd->idx = idx;
    cmd->val = val;
    Commit_1403DF1B0(sizeof(CmdSetInt));
}

static DECOMP_NOINLINE void __fastcall QueueFloat_1403B1D20(void* /*unused*/, MaterialObj* self, s16 idx, float val)
{
    CommandBuffer* buf = Reserve_1403DE660(PlaybackFloat_1403B1ED0, sizeof(CmdSetFloat), 7);
    CmdSetFloat* cmd = reinterpret_cast<CmdSetFloat*>(buf->data + buf->writeOffset);
    std::memset(reinterpret_cast<u8*>(cmd) + offsetof(CmdSetFloat, idx), 0, sizeof(u64));
    cmd->fn = reinterpret_cast<void*>(&DispatchFloat_1403B2068);
    cmd->mat = self;
    cmd->idx = idx;
    cmd->val = val;
    Commit_1403DF1B0(sizeof(CmdSetFloat));
}

static FORCEINLINE void ClearUndefinedFlag(s8* flags)
{
    if (*flags < 0)
    {
        uintptr_t addr = reinterpret_cast<uintptr_t>(flags);
        uintptr_t off = addr & 3;
        volatile long* word = reinterpret_cast<volatile long*>(addr - off);
        u8 shift = static_cast<u8>(off) * 8;
        unsigned long bit = 0x80UL << shift;
        long oldVal;
        do {
            oldVal = *word;
        } while (_InterlockedCompareExchange(word, oldVal & ~bit, oldVal) != oldVal);
    }
}

static FORCEINLINE void CMaterial_SetPtrInner(MaterialObj* self, s16 idx, const void* val)
{
    s32 mode = g_MaterialMode;
    if (!ChangePointer_1403DD950(&self->params38, idx, mode, val))
        return;
    if (mode == 1)
    {
        self->changeCount124 += (static_cast<u8>(self->params38[idx].flags) & 1);
        return;
    }
    QueuePointer_1403B1C40(nullptr, self, idx, val);
}

static FORCEINLINE void CMaterial_SetIntInner(MaterialObj* self, s16 idx, s32 val)
{
    s32 i = idx;
    s32 mode = g_MaterialMode;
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
        ClearUndefinedFlag(&p->flags);
    }
    if (mode == 1)
        self->changeCount124 += (static_cast<u8>(self->params38[i].flags) & 1);
    else
        QueueInt_1403B1CB0(nullptr, self, idx, val);
}

// @decomp va=0x1403b0cb0 symbol=CMaterial_vfunc_127 status=cleaned name=CMaterial::vfunc_127 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_vfunc_127(MaterialObj* self, s16 idx, const void* val)
{
    s32 mode = g_MaterialMode;
    CMaterial_SetPtrInner(self, idx, val);
    if (mode != 1)
        QueuePointer_1403B1C40(nullptr, self, idx, val);
}

// @decomp va=0x1403b0e40 symbol=CMaterial_vfunc_128 status=cleaned name=CMaterial::vfunc_128 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_vfunc_128(MaterialObj* self, s16 idx, s32 val)
{
    s32 mode = g_MaterialMode;
    CMaterial_SetIntInner(self, idx, val);
    if (mode != 1)
        QueueInt_1403B1CB0(nullptr, self, idx, val);
}

// @decomp va=0x1403b0f40 symbol=CMaterial_vfunc_119 status=cleaned name=CMaterial::vfunc_119 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_vfunc_119(MaterialObj* self, s16 idx, float val)
{
    s32 i = idx;
    s32 mode = g_MaterialMode;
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
            unsigned long bit = 0x80UL << shift;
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
        QueueFloat_1403B1D20(nullptr, self, idx, val);
}
