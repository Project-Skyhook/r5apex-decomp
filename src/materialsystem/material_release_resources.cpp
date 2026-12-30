// @decomp-flags /d2SSAOptimizer-
#include "tier0/memalloc.h"
#include <intrin.h>
#include <cstring>

namespace MaterialRelease
{

struct CmdBuf
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};

struct MaterialFlags
{
    u8 pad00[0x14];
    u32 flags14;
    u32 flags18;
    u8 pad1C[0x1C];
    u16 word38;
    u8 pad3A[0x0E];
    void* ptr48;
    void* ptr50;
    void* volatile ptr58;
    u8 pad60[0x10];
    struct Entry
    {
        void* a;
        void* b;
    }* entries70;
    u8 pad78[0x10];
    s32 count88;
};

extern "C"
{
CmdBuf* __fastcall Reserve_1403DE660(void(*play)(CmdBuf*), u32 size, u32 align);
void __fastcall Commit_1403DF1B0(u32 size);
void __fastcall Flush_1403DF090();
void Play_1403CB500(CmdBuf*);
void Dispatch_1403D6EC0();

extern s32 g_flag_14171A9B4;
}

template <typename Cmd>
static FORCEINLINE Cmd* AllocCmd(void(*play)(CmdBuf*))
{
    const u32 sz = sizeof(Cmd);
    CmdBuf* buf = Reserve_1403DE660(play, sz, 7);
    auto addr = buf->data + buf->writeOffset;
    return reinterpret_cast<Cmd*>(addr);
}

static FORCEINLINE void FreeMem(void* p)
{
    MemAlloc_Get()->FreeImpl(p);
}

} // namespace MaterialRelease

using namespace MaterialRelease;

static FORCEINLINE void ClearEntries(MaterialFlags* self)
{
    MaterialFlags::Entry* it = self->entries70;
    MaterialFlags::Entry* end = it + self->count88;
    if (it < end)
    {
        do
        {
            FreeMem(it->b);
            ++it;
        } while (it < end);
    }
    *reinterpret_cast<volatile s32*>(&self->count88) = 0;
}

static FORCEINLINE void ReleaseSecondary(MaterialFlags* self)
{
    if (void* p = self->ptr58)
    {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(__fastcall*)(void*)>(vtbl[2])(p);
        self->ptr58 = nullptr;
    }
}

// @decomp va=0x1403d5bc0 size=375 status=cleaned symbol=Material_ReleaseResources name=Material_ReleaseResources subsys=rendering
extern "C" DECOMP_NOINLINE void Material_ReleaseResources(MaterialFlags* self)
{
    FreeMem(self->ptr50);
    self->ptr50 = nullptr;

    ClearEntries(self);

    ReleaseSecondary(self);

    if (self->ptr48 && (static_cast<u8>((self->flags18 >> 1)) & 1))
    {
        if (g_flag_14171A9B4 < 2)
        {
            struct Cmd
            {
                void (*dispatch)();
                MaterialFlags* mat;
                u8 flag;
                u8 pad11[7];
            };
            static_assert(sizeof(Cmd) == 0x18, "Cmd size");
            Cmd* cmd = AllocCmd<Cmd>(Play_1403CB500);
            std::memset(&cmd->flag, 0, sizeof(u64));
            cmd->dispatch = Dispatch_1403D6EC0;
            u64 selfValue;
            _addcarry_u64(0, reinterpret_cast<u64>(self), 0, &selfValue);
            self = reinterpret_cast<MaterialFlags*>(selfValue);
            cmd->mat = self;
            cmd->flag = 1;
            Commit_1403DF1B0(sizeof(Cmd));
            Flush_1403DF090();
            if (!(static_cast<u8>((self->flags14 >> 11)) & 1))
            {
                self->word38 = 0;
            }
        }
    }

    self->flags18 &= ~2u;
    if (self->ptr48)
    {
        FreeMem(self->ptr48);
        self->ptr48 = nullptr;
    }
}
