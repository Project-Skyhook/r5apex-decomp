// Source Engine: CAvi::DestroyAVIMaterial releases material/texture references and destroys movie entry.

#include "tier0/platform.h"

struct Material
{
    struct VTable
    {
        void *pad[13];
        void (*Release)(Material *);
    } *vtable;
};

struct Texture
{
    struct VTable
    {
        void *pad[15];
        void (*Release)(Texture *, int);
        void (*SetRegenerator)(Texture *, void *, bool);
        void *pad2[13];
        void (*DeleteIfUnreferenced)(Texture *);
    } *vtable;
};

struct AviMaterial
{
    struct VTable
    {
        void (*Destroy)(AviMaterial *, unsigned);
    } *vtable;
    Material *material;
    bool borrowed;
    Texture *texture;
    void *file, *stream, *frame;
    byte pad[24];
    void *dc, *bitmap;
};

struct AviMaterialNode
{
    AviMaterial *material;
    u16 prev, next;
    int pad;
};

struct AviMaterialList
{
    AviMaterialNode *nodes;
    s64 capacity, grow;
    u16 head, tail, freeHead, count;
};

struct AviSystem
{
    byte pad[0x40];
    AviMaterialList list;
};

extern "C" __declspec(dllimport) unsigned long AVIStreamRelease(void *);
extern "C" __declspec(dllimport) unsigned long AVIFileRelease(void *);
extern "C" __declspec(dllimport) int AVIStreamGetFrameClose(void *);
extern "C" __declspec(dllimport) int DeleteObject(void *);
extern "C" __declspec(dllimport) int DeleteDC(void *);
extern "C" void UnlinkMaterial_1402ACA30(AviMaterialList *, u16);
extern void *g_MaterialSystem_14D40B378;

// @decomp va=0x1402ac380 symbol=CAvi_DestroyAVIMaterial_1402AC380 status=cleaned name=CAvi::DestroyAVIMaterial subsys=engine_core
extern "C" DECOMP_NOINLINE void CAvi_DestroyAVIMaterial_1402AC380(AviSystem *self, u16 index)
{
    if (index == 0xffff)
        return;

    AviMaterialList &list = self->list;
    AviMaterial *avi = list.nodes[index].material;
    if (avi->frame)
    {
        AVIStreamGetFrameClose(avi->frame);
        avi->frame = nullptr;
    }
    if (avi->bitmap)
    {
        DeleteObject(avi->bitmap);
        avi->bitmap = nullptr;
    }
    if (avi->dc)
    {
        DeleteDC(avi->dc);
        avi->dc = nullptr;
    }
    if (avi->stream)
    {
        AVIStreamRelease(avi->stream);
        avi->stream = nullptr;
    }
    if (avi->material && g_MaterialSystem_14D40B378)
    {
        if (!avi->borrowed)
            avi->material->vtable->Release(avi->material);
        avi->material = nullptr;
    }
    if (avi->texture)
    {
        avi->texture->vtable->SetRegenerator(avi->texture, nullptr, true);
        if (avi->texture && g_MaterialSystem_14D40B378)
        {
            avi->texture->vtable->Release(avi->texture, -1);
            avi->texture->vtable->DeleteIfUnreferenced(avi->texture);
            avi->texture = nullptr;
        }
    }
    if (avi->file)
    {
        AVIFileRelease(avi->file);
        avi->file = nullptr;
    }

    avi = list.nodes[index].material;
    if (avi)
        avi->vtable->Destroy(avi, 1);
    UnlinkMaterial_1402ACA30(&list, index);
    list.nodes[index].next = list.freeHead;
    list.freeHead = index;
}
