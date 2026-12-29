// @decomp-ltcg
// @decomp-remove-flags /GT
// Rendering command queue helpers with inlined commit and TLS mode check.

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include <cstring>

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C" {
#pragma comment(linker, "/include:g_RendTlsPrefix_w3itls")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZA", long, read, write)
#pragma section(".tlsdata$ZZB", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_RendTlsPrefix_w3itls[0x10] = {};
#pragma comment(linker, "/include:g_TlsPad10Slot_w3itls")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZA")) s32 g_TlsPad10Slot_w3itls = 0;
#pragma comment(linker, "/include:g_TlsQueueModeSlot_w3itls")
#pragma comment(linker, "/alternatename:g_TlsQueueMode_w3itls=g_TlsQueueModeSlot_w3itls")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZB")) s32 g_TlsQueueModeSlot_w3itls = 0;

extern __declspec(thread) s32 g_TlsQueueMode_w3itls;
}

namespace RendCmdQTlsW3I {

struct CommandBuffer {
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);

struct CmdCbFlag {
    void (*fn)(u8);
    u8 flag;
};

extern "C" {
CommandBuffer* __fastcall Reserve_1403DE660_w3itls(Playback, u32 bytes, u32 alignmentMask);
void __fastcall Play_1403AB240_w3itls(CommandBuffer*);
extern u32 g_QueueWrite_w3itls;
extern u32 g_QueueRead_w3itls;
extern volatile long long g_QueuePending_w3itls;
extern u8 g_CallbackCount_w3itls;
extern void (*g_Callbacks_w3itls[])(u8);
}

template<class Command>
static __forceinline Command* Reserve(Playback playback) {
    u32 size = sizeof(Command);
    CommandBuffer* buffer = Reserve_1403DE660_w3itls(playback, size, size - (sizeof(Command) - alignof(Command) + 1));
    return reinterpret_cast<Command*>(buffer->data + buffer->writeOffset);
}

static __forceinline void ClearSlot(void* command, size_t offset) {
    std::memset(static_cast<u8*>(command) + offset, 0, sizeof(u64));
}

static __forceinline void CommitInline(u32 bytes) {
    u32 next = g_QueueWrite_w3itls + bytes;
    u32 read = g_QueueRead_w3itls;
    g_QueueWrite_w3itls = next;
    _InterlockedExchangeAdd64(&g_QueuePending_w3itls, static_cast<long long>(next) - static_cast<long long>(read));
}

} // namespace RendCmdQTlsW3I

using namespace RendCmdQTlsW3I;

// @decomp va=0x140407d40 size=104 status=cleaned symbol=Queue_InvokeByteCallback_w3i
extern "C" DECOMP_NOINLINE void Queue_InvokeByteCallback_w3i(void (*fn)(u8), u8 flag) {
    CmdCbFlag* cmd = Reserve<CmdCbFlag>(Play_1403AB240_w3itls);
    ClearSlot(cmd, offsetof(CmdCbFlag, flag));
    cmd->fn = fn;
    cmd->flag = flag;
    CommitInline(sizeof(CmdCbFlag));
}

// @decomp va=0x140403600 size=186 status=cleaned symbol=Queue_RunByteCallbacks_w3i
extern "C" DECOMP_NOINLINE void Queue_RunByteCallbacks_w3i(u8 flag) {
    if (g_TlsQueueMode_w3itls == 1) {
        CmdCbFlag* cmd = Reserve<CmdCbFlag>(Play_1403AB240_w3itls);
        ClearSlot(cmd, offsetof(CmdCbFlag, flag));
        cmd->fn = Queue_RunByteCallbacks_w3i;
        cmd->flag = flag;
        _ReadWriteBarrier();
        CommitInline(sizeof(CmdCbFlag));
        return;
    }
    for (u64 i = 0; i < g_CallbackCount_w3itls; ++i) {
        g_Callbacks_w3itls[i](flag);
    }
}
