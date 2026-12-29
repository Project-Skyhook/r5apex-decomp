#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: InitMaterials.
// ---------------------------------------------------------------------------

namespace Shattered
{

static FORCEINLINE byte Lower(byte c)
{
    return c >= 'A' && c <= 'Z' ? c + 32 : c;
}

static FORCEINLINE char *FindText(char *text, const char *search)
{
    if (!text || !search)
        return nullptr;
    for (; *text; ++text)
    {
        if (Lower(*text) != Lower(*search))
            continue;
        const char* match = text + 1;
        const char* test = search + 1;
        while (*test)
        {
            if (!*match)
                return nullptr;
            if (Lower(*match) != Lower(*test))
                break;
            ++match;
            ++test;
        }
        if (!*test)
            return text;
    }
    return nullptr;
}

struct Material
{
    struct Functions
    {
        void *pad[12];
        void (*AddRef)(Material*);
        void (*Release)(Material*);
        void *pad2[30];
        bool (*IsBorrowed)(Material*);
    } *vt;
};
struct Materials
{
    struct Functions
    {
        void *pad[103];
        Material *(*Find)(Materials*, const char*, byte, int, bool, void*);
    } *vt;
};
struct Renderable
{
    struct Functions
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};
struct ModelInfo
{
    struct Functions
    {
        void *pad[20];
        const char *(*GetName)(ModelInfo*, void*);
    } *vt;
};

extern "C" ModelInfo *g_ModelInfo_14D413E20;
extern "C" Materials *g_Materials_14D40B378;
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);

struct MaterialRef
{
    Material *material;
    bool borrowed;
    FORCEINLINE void Set(Material *replacement)
    {
        if (material == replacement)
            return;
        if (material && g_Materials_14D40B378)
        {
            if (!borrowed)
                material->vt->Release(material);
            material = nullptr;
        }
        material = replacement;
        if (replacement)
        {
            replacement->vt->AddRef(replacement);
            borrowed = material->vt->IsBorrowed(material);
        }
    }
};
struct EdgeTexture
{
    int index, style;
    MaterialRef ref;
};
struct Surface
{
    byte pad[16];
    Renderable render;
    byte pad2[0xd88 - 24];
    MaterialRef solid;
    byte pad3[0x18];
    EdgeTexture edges[4][3];
};

extern "C" void InitMaterial_14032C440(MaterialRef*, Material*);

static FORCEINLINE Material *FindMaterial(const char *name, int group)
{
    return g_Materials_14D40B378->vt->Find(g_Materials_14D40B378, name, 6, group, true, nullptr);
}

// @decomp va=0x140638e00 symbol=InitMaterials_140638E00 status=cleaned name=InitMaterials subsys=client_entities
extern "C" void InitMaterials_140638E00(Surface *self)
{
    auto functions = g_ModelInfo_14D413E20->vt;
    const char *name = functions->GetName(g_ModelInfo_14D413E20, self->render.vt->GetModel(&self->render));
    if (!name)
        return;

    char path[512], base[512], solid[512];
    strcpy(path, name);
    char *marker = FindText(path, "breakable");
    *marker = 0;
    strcpy(base, path);
    strcat(base, "shattered");
    strcat(base, marker + 9);
    strcpy(solid, base);
    strcat(solid, "_solid");
    InitMaterial_14032C440(&self->solid, FindMaterial(solid, 3));

    for (int edge = 0; edge < 4; ++edge)
    {
        for (int style = 0; style < 3; ++style)
        {
            Format_14047CBE0(path, sizeof(path), "%s_0%d%c", base, 3 - style, "abcd"[edge]);
            Materials *system = g_Materials_14D40B378;
            EdgeTexture& texture = self->edges[edge][style];
            texture.index = 0xffff;
            texture.style = style;
            texture.ref.Set(system->vt->Find(system, path, 6, 9, true, nullptr));
        }
    }
}
}
