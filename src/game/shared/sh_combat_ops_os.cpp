// @decomp-flags /Os
// Queued weapon command enqueuer helper.

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include <cstring>

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

#define DECOMP_NOINLINE __declspec(noinline)

struct CmdBuf_w3e_os {
    void* reserved;
    u8* data;
    u32 writeOffset;
};

extern "C" {
    extern void* g_AllocOwner_w3e_os;
    extern CmdBuf_w3e_os* (*g_pfnReserve_w3e_os)(void(*)(CmdBuf_w3e_os*), u32, u32);
    extern void (*g_pfnCommit_w3e_os)(u32);
    void PlayWeaponCmd_w3e_os(CmdBuf_w3e_os*);
    void ExecWeaponCmd_w3e_os(void*, void*, u32, void*);
}

// @decomp va=0x140aa8880 size=111 status=cleaned symbol=QueueWeaponCmd_aa8880_w3e
extern "C" DECOMP_NOINLINE void QueueWeaponCmd_aa8880_w3e(void*, void*, void* a, void*, void* b) {
    struct Command {
        decltype(&ExecWeaponCmd_w3e_os) execute;
        void* owner;
        void* a;
        u32 flag;
        void* b;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    void* owner = g_AllocOwner_w3e_os;
    CmdBuf_w3e_os* buf = g_pfnReserve_w3e_os(PlayWeaponCmd_w3e_os, sizeof(Command), sizeof(Command) - 0x21);
    u64 addr;
    _addcarry_u64(0, buf->writeOffset, reinterpret_cast<u64>(buf->data), &addr);
    Command* cmd = reinterpret_cast<Command*>(addr);
    std::memset(&cmd->flag, 0, sizeof(u64));
    cmd->execute = ExecWeaponCmd_w3e_os;
    cmd->b = b;
    cmd->owner = owner;
    cmd->a = a;
    cmd->flag = 1;
    g_pfnCommit_w3e_os(sizeof(Command));
}
