// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <cstring>
#include <cstddef>

namespace
{
struct Material
{
    byte pad[0x40];
    u32* data[2];
    byte gap[0x124 - 0x50];
    unsigned generation;
};
struct CommandBuffer
{
    void* reserved;
    byte* data;
    u32 writeOffset;
};
extern "C" __declspec(thread) int g_MaterialMode;
extern "C" void Flush_1403DF090();
extern "C" void CMaterial_SetVarInt0(Material*, int);
extern "C" void IssueQueuedCall_140223ED0(CommandBuffer*);
extern "C" CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
extern "C" void Commit_1403DF1B0(u32);
extern "C" bool CMaterial_Precache_1403ACCC0(Material*);
extern "C" void SetErrorShader_1403ACDE0(Material*);

struct Command
{
    decltype(&CMaterial_SetVarInt0) run;
    Material* material;
    u32 value, pad;
};
}

// @decomp va=0x1403ad1d0 symbol=Material_SetFlag_1403AD1D0 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Material_SetFlag_1403AD1D0(Material* self, u32 flag, bool enable)
{
    Flush_1403DF090();
    u32* data = self->data[g_MaterialMode];
    u32 current = data ? *data : 0;
    bool wasEnabled = (current & flag) != 0;
    if (wasEnabled == enable)
        return;
    u32* base = self->data[0];
    u32 oldValue = *base;
    u32 newValue = enable ? (oldValue | flag) : (oldValue & ~flag);
    if (oldValue != newValue)
    {
        *base = newValue;
        CommandBuffer* buffer = Reserve_1403DE660(IssueQueuedCall_140223ED0, sizeof(Command), 7);
        auto* cmd = reinterpret_cast<Command*>(buffer->data + buffer->writeOffset);
        std::memset(reinterpret_cast<byte*>(cmd) + offsetof(Command, value), 0, sizeof(u64));
        cmd->run = CMaterial_SetVarInt0;
        cmd->material = self;
        cmd->value = newValue;
        Commit_1403DF1B0(sizeof(Command));
    }
    if (!CMaterial_Precache_1403ACCC0(self))
        SetErrorShader_1403ACDE0(self);
    ++self->generation;
}
