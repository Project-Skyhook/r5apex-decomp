// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct alignas(16) Matrix { __m128 rows[4]; };

struct View
{
    float origin[3];
    int gap0c;
    float right[3];
    int gap1c[5];
    float up[3];
    byte reserved3C[0x44];
    Matrix transform;
    byte reservedC0[0xd8];
    int mode;
    byte reserved19C[0xc];
    int width, height;
};

struct ParticleDrawData
{
    Matrix transform;
    float origin[3], right[3], up[3];
    float width, height;
    int mode;
};

struct ParticleCollection
{
    byte reserved[0x1b0];
    u16 handle;
};

extern "C" void PrepareView_1403FB040(const View*);
extern "C" ParticleDrawData* (*g_AllocParticleData_14C1DF350)(u32, byte);
extern "C" u16* (*g_AllocParticleCommand_14C1DF320)(u32, u32);

}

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

// Keep the particle command writer visible to the link-time optimizer.
static DECOMP_NOINLINE void QueueWeaponCmd_aa8880_w3e(void*, void*, void* a, void*, void* b) {
    struct Command {
        decltype(&ExecWeaponCmd_w3e_os) execute;
        void* owner;
        void* a;
        u64 flag;
        void* b;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    void* owner = g_AllocOwner_w3e_os;
    CmdBuf_w3e_os* buf = g_pfnReserve_w3e_os(PlayWeaponCmd_w3e_os, sizeof(Command), alignof(Command) - 1);
    Command* cmd = reinterpret_cast<Command*>(buf->data + buf->writeOffset);
    cmd->execute = ExecWeaponCmd_w3e_os;
    cmd->b = b;
    cmd->owner = owner;
    cmd->a = a;
    cmd->flag = 1;
    g_pfnCommit_w3e_os(sizeof(Command));
}

// @decomp va=0x140afb3e0 symbol=RenderScriptParticles_140AFB3E0 status=cleaned name=C_OP_RenderScripts::vfunc_50 subsys=particles
extern "C" DECOMP_NOINLINE void RenderScriptParticles_140AFB3E0(void* context, const View** view, const ParticleCollection* particles, void* unused, void*)
{
    PrepareView_1403FB040(*view);
    const View* source = *view;
    ParticleDrawData* data = g_AllocParticleData_14C1DF350(sizeof(ParticleDrawData), 0xa5);
    data->origin[0] = source->origin[0];
    data->origin[1] = source->origin[1];
    data->origin[2] = source->origin[2];
    data->right[0] = source->right[0];
    data->right[1] = source->right[1];
    data->right[2] = source->right[2];
    auto* up = data->up;
    const auto* upInput = source->up;
    up[0] = upInput[0];
    up[1] = upInput[1];
    up[2] = upInput[2];
    data->transform = source->transform;
    data->width = float(source->width);
    data->height = float(source->height);
    data->mode = source->mode;
    u16* command = g_AllocParticleCommand_14C1DF320(2, 2);
    *command = particles->handle;
    QueueWeaponCmd_aa8880_w3e(context, view, command, unused, data);
}
