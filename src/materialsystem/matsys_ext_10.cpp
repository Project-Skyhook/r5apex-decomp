// Source Engine materialsystem: CMaterialSystem::ReloadMaterialRenderState, CMaterialSystem::ReleaseMaterialRenderState, CMaterialSystem::ReloadResidentMaterials, and CMaterialSystem::PurgeUnusedMaterials helpers.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>
#include <new>

namespace
{
struct Texture
{
    void** methods;
};
struct Links
{
    u16 left;
    u16 right;
    u16 parent;
    u16 tag;
};
struct Node
{
    u64 key;
    Texture* texture;
    Links links;
};
struct TextureTree
{
    void* less;
    Node* nodes;
    u8 reserved[16];
    u16 root;
    u16 size;
};

struct MaterialSystem
{
    u8 prefix[0x3d0];
    TextureTree textures;
};
struct CommandBuffer
{
    u64 reserved;
    u8* data;
    u32 offset;
};
struct ModeCommand
{
    void (*execute)(u8);
    u8 enabled;
    u8 reserved[7];
};
extern "C" Links* TreeLinks_1403B2D20(TextureTree*, u16);
extern "C" CommandBuffer* (*g_pfnReserve_14C1DF318)(void (*)(CommandBuffer*), u32, u32);
extern "C" void (*g_pfnCommit_14C1DF328)(u32);
extern "C" CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
extern "C" void Commit_1403DF1B0(u32);
extern "C" void IssueQueuedCall_14026AA50(CommandBuffer*);
extern "C" void Play_1403AB240(CommandBuffer*);
extern "C" void ResetDrawState_14041AAF0();
extern "C" void SetMaterialMode_1401B3280(u8);

extern "C" void ResetMaterialPipeline_1403C0480();
extern "C" void ResetShaderState_140418420();
extern "C" void ProcessMaterialSnapshot_1403AC890(Texture**, u32);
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

FORCEINLINE void QueueTask(void (*task)())
{
    auto* buffer = g_pfnReserve_14C1DF318(IssueQueuedCall_14026AA50, sizeof(task), sizeof(task) - 1);
    *reinterpret_cast<void (**)()>(buffer->data + buffer->offset) = task;
    g_pfnCommit_14C1DF328(sizeof(task));
}


struct Context
{
    void** methods;
};
extern "C" int ContextMode_14171A9B4;
extern "C" void RefreshRenderTargets_1403E63F0();

FORCEINLINE Context*& GetContextSlot()
{
    auto* slots = reinterpret_cast<const u64*>(__readgsqword(0x58));
    const u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0x18));
    return *reinterpret_cast<Context**>(offset + slots[0]);
}

FORCEINLINE u16 Leftmost(TextureTree* tree, u16 index)
{
    while (TreeLinks_1403B2D20(tree, index)->left != 0xffff)
        index = TreeLinks_1403B2D20(tree, index)->left;
    return index;
}

FORCEINLINE u16 NextTexture(TextureTree* tree, u16 index)
{
    const u16 right = TreeLinks_1403B2D20(tree, index)->right;
    const auto* links = TreeLinks_1403B2D20(tree, index);
    if (right != 0xffff)
        return Leftmost(tree, links->right);

    u16 parent = links->parent;
    while (TreeLinks_1403B2D20(tree, TreeLinks_1403B2D20(tree, index)->parent)->right == index)
    {
        index = parent;
        if (index == 0xffff)
            break;
        parent = TreeLinks_1403B2D20(tree, index)->parent;
    }
    return parent;
}
}

// @decomp va=0x1403c00d0 symbol=ReloadMaterialRenderState_1403C00D0 status=cleaned name=CMaterialSystem::ReloadMaterialRenderState subsys=rendering
extern "C" DECOMP_NOINLINE void ReloadMaterialRenderState_1403C00D0(MaterialSystem* self)
{
    auto* reset = g_pfnReserve_14C1DF318(IssueQueuedCall_14026AA50, sizeof(&ResetDrawState_14041AAF0), sizeof(&ResetDrawState_14041AAF0) - 1);
    *reinterpret_cast<void (**)()>(reset->data + reset->offset) = ResetDrawState_14041AAF0;
    g_pfnCommit_14C1DF328(sizeof(&ResetDrawState_14041AAF0));

    auto* tree = &self->textures;
    for (u16 index = Leftmost(tree, tree->root); index != 0xffff; index = NextTexture(tree, index))
    {
        auto* material = self->textures.nodes[index].texture;
        reinterpret_cast<void (*)(Texture*)>(material->methods[0x88 / 8])(material);
    }

    auto* buffer = Reserve_1403DE660(Play_1403AB240, sizeof(ModeCommand), 7);
    auto* command = reinterpret_cast<ModeCommand*>(buffer->data + buffer->offset);
    std::memset(&command->enabled, 0, sizeof(u64));
    command->execute = SetMaterialMode_1401B3280;
    command->enabled = 1;
    Commit_1403DF1B0(sizeof(ModeCommand));
}

// @decomp va=0x1403c02a0 symbol=ReleaseMaterialRenderState_1403C02A0 status=cleaned name=CMaterialSystem::ReleaseMaterialRenderState subsys=rendering
extern "C" DECOMP_NOINLINE void ReleaseMaterialRenderState_1403C02A0(MaterialSystem* self)
{
    auto* tree = &self->textures;
    if (Leftmost(tree, tree->root) == 0xffff)
        return;

    if (ContextMode_14171A9B4 < 2)
    {
        auto& current = GetContextSlot();
        auto* context = current;
        reinterpret_cast<void (*)(Context*)>(context->methods[0])(context);
        context = current;
        if (context)
            reinterpret_cast<void (*)(Context*, u32, u32)>(context->methods[2])(context, 0, 0xffff);
    }

    for (u16 index = Leftmost(tree, tree->root); index != 0xffff; index = NextTexture(tree, index))
    {
        auto* material = self->textures.nodes[index].texture;
        reinterpret_cast<void (*)(Texture*)>(material->methods[0x430 / 8])(material);
    }
    RefreshRenderTargets_1403E63F0();
}

// @decomp va=0x1403c09f0 symbol=ReloadResidentMaterials_1403C09F0 status=cleaned name=CMaterialSystem::ReloadResidentMaterials subsys=rendering
extern "C" DECOMP_NOINLINE void ReloadResidentMaterials_1403C09F0(MaterialSystem* self, void (*prepare)())
{
    auto* tree = &self->textures;
    for (u16 index = Leftmost(tree, tree->root); index != 0xffff; index = NextTexture(tree, index))
    {
        auto* material = self->textures.nodes[index].texture;
        if (reinterpret_cast<int (*)(Texture*)>(material->methods[0x420 / 8])(material) > 0 &&
            !reinterpret_cast<bool (*)(Texture*)>(material->methods[0x458 / 8])(material))
            goto reload;
    }
    return;

reload:
    for (u16 index = Leftmost(tree, tree->root); index != 0xffff; index = NextTexture(tree, index))
    {
        auto* material = self->textures.nodes[index].texture;
        if (reinterpret_cast<int (*)(Texture*)>(material->methods[0x420 / 8])(material) > 0)
        {
            if (prepare)
                prepare();
            reinterpret_cast<void (*)(Texture*)>(material->methods[0x298 / 8])(material);
        }
    }
}

FORCEINLINE void* operator new[](size_t bytes, MaterialSnapshotAllocation) noexcept
{
    auto* allocator = GetAllocator();
    return reinterpret_cast<void* (*)(Allocator*, size_t)>(allocator->methods[1])(allocator, bytes);
}

// @decomp va=0x1403c04c0 symbol=PurgeUnusedMaterials_1403C04C0 status=cleaned name=CMaterialSystem::PurgeUnusedMaterials subsys=rendering
extern "C" DECOMP_NOINLINE void PurgeUnusedMaterials_1403C04C0(MaterialSystem* self)
{
    auto* tree = &self->textures;
    bool anyPurged = false;
    bool purged;
    do
    {
        purged = false;
        for (u16 index = Leftmost(tree, tree->root); index != 0xffff;)
        {
            auto* material = self->textures.nodes[index].texture;
            index = NextTexture(tree, index);
            if (!reinterpret_cast<int (*)(Texture*)>(material->methods[0x418 / 8])(material))
            {
                anyPurged = true;
                purged = true;
                reinterpret_cast<void (*)(Texture*)>(material->methods[0x2d8 / 8])(material);
            }
        }
    } while (purged);

    if (ContextMode_14171A9B4 < 2 && anyPurged)
    {
        QueueTask(ResetMaterialPipeline_1403C0480);
        if (self->textures.size)
        {
            u32 count = 0;
            auto** materials = new (MaterialSnapshotAllocation{}) Texture*[self->textures.size];
            for (u16 index = Leftmost(tree, tree->root); index != 0xffff; index = NextTexture(tree, index))
                materials[count++] = self->textures.nodes[index].texture;
            ProcessMaterialSnapshot_1403AC890(materials, count);
            auto* allocator = GetAllocator();
            reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, materials);
        }
        QueueTask(ResetShaderState_140418420);
    }
    RefreshRenderTargets_1403E63F0();
}

