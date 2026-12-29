// Material system: refreshes material LOD settings and queues render-thread updates.
// @decomp-ltcg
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
    u8 pad[0x940 - 0x3d0 - sizeof(TextureTree)];
    void (**callbacks)();
    u8 pad2[16];
    int count;
};
struct CommandBuffer
{
    u64 reserved;
    u8* data;
    u32 offset;
};
extern "C" Links* TreeLinks_1403B2D20(TextureTree*, u16);
extern "C" CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
extern "C" void Commit_1403DF1B0(u32);
extern "C" void IssueQueuedCall_140223EB0(CommandBuffer*);
extern "C" void SetClampedRenderLod_140414280(int);
extern "C" int g_Lod_1635A6508;
extern "C" volatile float g_Distance_1635A650C;
extern "C" volatile float g_Scale_1635A6510;
extern "C" u32 g_RenderFlags_1635A651C;
extern "C" void Play_1403CBA80(CommandBuffer*);
extern "C" void Exec_1404142F0(bool, float, float);

static DECOMP_NOINLINE void QueuedRender_PushBoolFloatFloat(void*, bool flag, float a, float b)
{
    struct Cmd
    {
        void (*execute)(bool, float, float);
        bool flag;
        u8 pad[3];
        float a;
        float b;
        u32 reserved;
    };
    CommandBuffer* buffer = Reserve_1403DE660(Play_1403CBA80, sizeof(Cmd), 7);
    auto cmd = reinterpret_cast<Cmd*>(buffer->data + buffer->offset);
    std::memset(&cmd->flag, 0, 16);
    cmd->execute = Exec_1404142F0;
    cmd->a = a;
    cmd->b = b;
    cmd->flag = flag;
    Commit_1403DF1B0(sizeof(Cmd));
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

// @decomp va=0x1403be010 symbol=RefreshMaterialSettings_1403BE010 status=cleaned name=RefreshMaterialSettings subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RefreshMaterialSettings_1403BE010(MaterialSystem* self)
{
    auto* tree = &self->textures;
    for (u16 index = Leftmost(tree, tree->root); index != 0xffff; index = NextTexture(tree, index))
    {
        auto* material = self->textures.nodes[index].texture;
        if (material)
            reinterpret_cast<void (*)(Texture*)>(material->methods[0x4a8 / 8])(material);
    }

    struct Command { void (*execute)(int); int lod; int pad; };
    int lod = g_Lod_1635A6508;
    u32 size;
    _addcarry_u32(0, sizeof(Command), 0, &size);
    CommandBuffer* buffer = Reserve_1403DE660(IssueQueuedCall_140223EB0, size, size - 9);
    u64 address;
    _addcarry_u64(0, buffer->offset, u64(buffer->data), &address);
    auto command = reinterpret_cast<Command*>(address);
    std::memset(&command->lod, 0, sizeof(u64));
    command->execute = SetClampedRenderLod_140414280;
    command->lod = lod;
    Commit_1403DF1B0(sizeof(Command));

    QueuedRender_PushBoolFloatFloat(self, (g_RenderFlags_1635A651C >> 26) & 1, g_Distance_1635A650C, g_Scale_1635A6510);
    for (int i = 0; i < self->count; ++i)
    {
        auto base = _mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(self->callbacks)));
        reinterpret_cast<void (**)()>(base)[i]();
    }
}

