// CColorCorrectionMgr script release helper.

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include <cstring>

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

namespace ColorCorrW3I {

struct CommandBuffer {
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);

extern "C" {
CommandBuffer* __fastcall Reserve_1403DE660_w3icc(Playback, u32 bytes, u32 alignmentMask);
void __fastcall Commit_1403DF1B0_w3icc(u32 bytes);
void __fastcall Play_140223EB0_w3icc(CommandBuffer*);
void __fastcall Exec_1403AAA40_w3icc();
void __fastcall RemoveCCError_w3icc(const char* fmt, ...);
void __fastcall RemoveCCPrep_w3icc(void* self, u64 handle, u8 flag);
extern void* g_pMatSys_w3icc;
}

template<class Command>
static __forceinline Command* Reserve(Playback playback) {
    u32 size;
    _addcarry_u32(0, sizeof(Command), 0, &size);
    CommandBuffer* buffer = Reserve_1403DE660_w3icc(playback, size, size - (sizeof(Command) - alignof(Command) + 1));
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

static __forceinline void ClearSlot(void* command, size_t offset) {
    std::memset(static_cast<u8*>(command) + offset, 0, sizeof(u64));
}

struct CmdRemoveCC {
    void (*execute)();
    u32 handle;
};

struct CMatRenderContextPtr {
    void* p;
    CMatRenderContextPtr() {
        void** vt = *reinterpret_cast<void***>(g_pMatSys_w3icc);
        p = reinterpret_cast<void* (__fastcall*)(void*)>(vt[0x3f0 / 8])(g_pMatSys_w3icc);
    }
    ~CMatRenderContextPtr() {
        if (p) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void (__fastcall*)(void*)>(vt[0x8 / 8])(p);
        }
    }
};

struct ColorCorrSlot {
    u8 pad00[8];
    u64 handle;
};

struct ColorCorrMgr {
    ColorCorrSlot slots[33];
    s32 monitorIndices[3];
};

} // namespace ColorCorrW3I

using namespace ColorCorrW3I;

// @decomp va=0x1405ac010 size=283 status=cleaned symbol=CColorCorrectionMgr_ScriptRelease_w3i
extern "C" DECOMP_NOINLINE void CColorCorrectionMgr_ScriptRelease_w3i(ColorCorrMgr* self, s32 index) {
    ColorCorrSlot* slot = &self->slots[index];
    u8* active = reinterpret_cast<u8*>(slot) + 0x15;
    if (!*active) {
        return;
    }
    for (s32 i = 0; i < 3; ++i) {
        if (index == self->monitorIndices[i]) {
            RemoveCCError_w3icc(
                "CColorCorrectionMgr::ScriptRelease: Cannot release index %i. It is in use by monitor %i.\n",
                index,
                i);
            return;
        }
    }
    u64 handle = slot->handle;
    if (!handle) {
        RemoveCCError_w3icc("RemoveColorCorrection called on INVALID_CLIENT_CCHANDLE");
    } else {
        RemoveCCPrep_w3icc(self, handle, 1);
        CMatRenderContextPtr ctx;
        if (static_cast<u32>(static_cast<u32>(handle) + 0x6000000u) <= 0xffffffu) {
            CmdRemoveCC* cmd = Reserve<CmdRemoveCC>(Play_140223EB0_w3icc);
            ClearSlot(cmd, offsetof(CmdRemoveCC, handle));
            cmd->execute = Exec_1403AAA40_w3icc;
            cmd->handle = static_cast<u32>(handle);
            Commit_1403DF1B0_w3icc(sizeof(CmdRemoveCC));
        } else {
            void** vt = *reinterpret_cast<void***>(ctx.p);
            reinterpret_cast<void (__fastcall*)(void*, u32)>(vt[0x540 / 8])(ctx.p, static_cast<u32>(handle));
            goto release_nonnull;
        }
        if (ctx.p) {
        release_nonnull:
            void** vt = *reinterpret_cast<void***>(ctx.p);
            reinterpret_cast<void (__fastcall*)(void*)>(vt[0x8 / 8])(ctx.p);
            ctx.p = nullptr;
        }
    }
    slot->handle = 0;
    *active = 0;
}
