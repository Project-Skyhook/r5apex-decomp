// CColorCorrectionMgr removal and script release helpers.

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include <cstring>

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

namespace ColorCorrW3H {

struct CommandBuffer {
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);

extern "C" {
CommandBuffer* __fastcall Reserve_1403DE660_w3hcc(Playback, u32 bytes, u32 alignmentMask);
void __fastcall Commit_1403DF1B0_w3hcc(u32 bytes);
void __fastcall Play_140223EB0_w3hcc(CommandBuffer*);
void __fastcall Exec_1403AAA40_w3hcc();
void __fastcall RemoveCCError_w3hcc(const char* fmt, ...);
void __fastcall RemoveCCPrep_w3hcc(void* self, u64 handle, u8 flag);
extern void* g_pMatSys_w3hcc;
}

template<class Command>
static __forceinline Command* Reserve(Playback playback) {
    u32 size;
    _addcarry_u32(0, sizeof(Command), 0, &size);
    CommandBuffer* buffer = Reserve_1403DE660_w3hcc(playback, size, size - (sizeof(Command) - alignof(Command) + 1));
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
        void** vt = *reinterpret_cast<void***>(g_pMatSys_w3hcc);
        p = reinterpret_cast<void* (__fastcall*)(void*)>(vt[0x3f0 / 8])(g_pMatSys_w3hcc);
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
    u8 pad10[5];
    u8 active;
    u8 pad16[2];
};

static __forceinline void RemoveColorCorrectionImpl(void* self, u64 handle) {
    if (!handle) {
        RemoveCCError_w3hcc("RemoveColorCorrection called on INVALID_CLIENT_CCHANDLE");
        return;
    }
    RemoveCCPrep_w3hcc(self, handle, 1);
    CMatRenderContextPtr ctx;
    if (static_cast<u32>(static_cast<u32>(handle) + 0x6000000u) <= 0xffffffu) {
        CmdRemoveCC* cmd = Reserve<CmdRemoveCC>(Play_140223EB0_w3hcc);
        ClearSlot(cmd, offsetof(CmdRemoveCC, handle));
        cmd->execute = Exec_1403AAA40_w3hcc;
        cmd->handle = static_cast<u32>(handle);
        Commit_1403DF1B0_w3hcc(sizeof(CmdRemoveCC));
    } else {
        void** vt = *reinterpret_cast<void***>(ctx.p);
        reinterpret_cast<void (__fastcall*)(void*, u32)>(vt[0x540 / 8])(ctx.p, static_cast<u32>(handle));
    }
}

} // namespace ColorCorrW3H

using namespace ColorCorrW3H;

// @decomp va=0x1405ab110 size=174 status=cleaned symbol=CColorCorrectionMgr_Remove_w3h
extern "C" DECOMP_NOINLINE void CColorCorrectionMgr_Remove_w3h(void* self, u64 handle) {
    RemoveColorCorrectionImpl(self, handle);
}
