// Material system: processes a snapshot list of material/texture entries.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>
#include <new>

namespace
{
struct Material
{
    byte reserved[0x10];
    void* shader;
    byte pad18[4];
    u16 name;
    byte pad1e[8];
    u16 flags;
    byte pad28[16];
    byte params[0x28];
    byte state[0xc4];
    int generation;
};
struct Texture
{
    void** methods;
    FORCEINLINE bool Skip() { return reinterpret_cast<bool (*)(Texture*)>(methods[44])(this); }
    FORCEINLINE Material* Get() { return reinterpret_cast<Material* (*)(Texture*)>(methods[11])(this); }
};

struct Snapshot
{
    int status;
    void* shader;
    void* params;
    void* state;
    const char* name;
};

struct Manager { void** methods; };
struct Callback
{
    void (*fn)(Manager*, Snapshot*, u32);
    int adjust;
};
struct Command
{
    Callback callback;
    Manager* manager;
    Snapshot* snapshots;
    struct { u32 value, reserved; } count;
};

struct CommandBuffer
{
    u64 reserved;
    u8* data;
    u32 offset;
};
struct Allocator
{
    void** methods;
};
struct MaterialSnapshotAllocation {};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
        g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
    return allocator;
}

extern "C" {
extern Manager g_Manager_141985E20;
extern int ContextMode_14171A9B4;
extern void* g_SymbolTable_14D40E7D0;
void InitializeSymbols_14047FDC0();
const char* GetSymbol_14033D690(void*, u16*);
void IssueQueuedCall_1403B1FF0(CommandBuffer*);
void ApplySnapshots_1403B2048(Manager*, Snapshot*, u32);
CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
void Commit_1403DF1B0(u32);
void Flush_1403DF090();
void Reset_1403ACDE0(Material*);
}
}

FORCEINLINE void* operator new[](size_t bytes, MaterialSnapshotAllocation) noexcept
{
    auto* allocator = GetAllocator();
    return reinterpret_cast<void* (*)(Allocator*, size_t)>(allocator->methods[1])(allocator, bytes);
}

// @decomp va=0x1403ac890 symbol=ProcessMaterialSnapshot_1403AC890 status=cleaned name=ProcessMaterialSnapshot subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ProcessMaterialSnapshot_1403AC890(Texture** materials, u32 count)
{
    bool skip = ContextMode_14171A9B4 >= 2;
    auto snapshots = new (MaterialSnapshotAllocation{}) Snapshot[count];
    memset(snapshots, 0, sizeof(Snapshot) * count);
    for (u32 i = 0; i < count; ++i)
    {
        if (materials[i]->Skip())
            continue;
        auto mat = materials[i]->Get();
        if ((mat->flags & 6) && !skip)
        {
            byte dirty;
            _addcarry_u8(0, static_cast<byte>(mat->flags) >> 5, 0, &dirty);
            if (dirty & 1)
            {
                reinterpret_cast<void (*)(Manager*, void*)>(g_Manager_141985E20.methods[11])(&g_Manager_141985E20, mat->state);
                mat->flags &= ~32;
            }
            if (mat->shader)
            {
                snapshots[i].status = 1;
                snapshots[i].shader = mat->shader;
                snapshots[i].params = mat->params;
                snapshots[i].state = mat->state;
                u16 name = mat->name;
                InitializeSymbols_14047FDC0();
                snapshots[i].name = GetSymbol_14033D690(g_SymbolTable_14D40E7D0, &name);
            }
        }
    }

    Callback callback = {ApplySnapshots_1403B2048, 0};
    u32 size;
    _addcarry_u32(0, sizeof(Command), 0, &size);
    auto buffer = Reserve_1403DE660(IssueQueuedCall_1403B1FF0, size, size - 33);
    u64 address;
    _addcarry_u64(0, buffer->offset, reinterpret_cast<u64>(buffer->data), &address);
    auto cmd = reinterpret_cast<Command*>(address);
    memset(&cmd->count, 0, sizeof(cmd->count));
    cmd->callback = callback;
    cmd->manager = &g_Manager_141985E20;
    cmd->snapshots = snapshots;
    cmd->count.value = count;
    Commit_1403DF1B0(sizeof(Command));
    Flush_1403DF090();

    for (u32 i = 0; i < count; ++i)
    {
        if (materials[i]->Skip())
            continue;
        auto mat = materials[i]->Get();
        if ((mat->flags & 6) && snapshots[i].status != 2)
            mat->flags |= 32;
        if (snapshots[i].status == 2)
            Reset_1403ACDE0(mat);
        ++mat->generation;
    }
    auto allocator = GetAllocator();
    reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, snapshots);
}
