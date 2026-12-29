#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CHudMessage::VidInit.
// ---------------------------------------------------------------------------

namespace
{
struct Texture
{
    const char* name;
    void* texture;
};
struct TextureEntry
{
    int left, right, parent, color;
    Texture data;
};
struct TextureMap
{
    bool (*less)(const Texture&, const Texture&);
    TextureEntry* entries;
    size_t capacity, growSize;
    int root;
};
struct HudMessage
{
    byte pad[0x4c8];
    void* titleLife;
    void* titleHalf;
};

extern "C" TextureMap g_Textures_1422CD618;
extern "C" TextureEntry* TreeLinks_140711BF0(TextureMap*, int);

static FORCEINLINE int Find(const char* name)
{
    auto& tree = g_Textures_1422CD618;
    Texture key;
    key.name = name;
    int i = tree.root;
    while (i != -1)
    {
        if (tree.less(key, tree.entries[i].data))
            i = TreeLinks_140711BF0(&tree, i)->left;
        else if (tree.less(tree.entries[i].data, key))
            i = TreeLinks_140711BF0(&tree, i)->right;
        else
            break;
    }
    return i;
}

static FORCEINLINE void* GetIcon(const char* name)
{
    int i = Find(name);
    return i == -1 ? nullptr : g_Textures_1422CD618.entries[i].data.texture;
}
}

// @decomp va=0x140725d20 symbol=HudMessage_VidInit_140725D20 status=cleaned name=CHudMessage::VidInit subsys=client_entities
extern "C" DECOMP_NOINLINE void HudMessage_VidInit_140725D20(HudMessage* hud)
{
    hud->titleHalf = GetIcon("title_half");
    hud->titleLife = GetIcon("title_life");
}
