// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include <cstddef>
#include "mathlib/vmatrix.h"

namespace
{
struct Header
{
    byte pad[0xa0];
    int boneCount, boneOffset;
    byte reserved[12];
    int hitboxOffset;
};
struct Bone { byte pad[0xac]; byte material; byte rest[11]; };
struct Hitbox { int bone; byte rest[40]; };
struct Set { int name, count, offset; };
struct Cache
{
    byte pad[12];
    u16 count, matrixOffset, indexOffset;
    byte gap[2];
    short indices[1];
};
struct Trace
{
    byte pad[0x40];
    const char* surface;
    byte material;
    byte gap;
    u16 flags;
    byte tail[0x68 - 0x4c];
    int hitbox;
};
struct Studio { void* reserved; Header* header; };
struct ModelInfo
{
    struct Methods { void* pad; void* (*GetModel)(ModelInfo*, int); } *methods;
};
struct Entity
{
    byte pad[0xde];
    short model;
    byte pad2[0xb44 - 0xe0];
    float scale;
    byte pad3[0xfd8 - 0xb48];
    Studio* studio;
};
static_assert(offsetof(Entity, studio) == 0xfd8, "Studio header offset");

extern "C" ModelInfo* g_models_14D4EC360;
extern "C" void LockStudio_140B4F170(Entity*);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" Cache* GetCache_140CC9A30(Entity*, bool, int);
extern "C" void* GetTransform_140B38600(Entity*);
extern "C" void Filter_140B4D210();
extern "C" bool Clip_1401D5230(const void*, Studio*, Set*, matrix3x4_t**, unsigned, void*, float, Trace*, void (*)());
}

// @decomp va=0x140cc9ea0 symbol=TestHitboxes_140CC9EA0 status=cleaned name=CBaseAnimating::TestHitboxes subsys=server_and_world
extern "C" DECOMP_NOINLINE bool TestHitboxes_140CC9EA0(Entity* __restrict self, const void* ray, unsigned mask, Trace* trace)
{
    if (!self->studio)
    {
        int model = self->model;
        if (g_models_14D4EC360->methods->GetModel(g_models_14D4EC360, model))
            LockStudio_140B4F170(self);
    }
    Studio* studio = self->studio;
    if (!studio || !studio->header)
        return false;
    Set* set = reinterpret_cast<Set*>(reinterpret_cast<byte*>(studio->header) + studio->header->hitboxOffset);
    if (!set || !set->count)
        return false;
    Cache* cache = GetCache_140CC9A30(self, true, 5);
    matrix3x4_t* bones[256];
    Clear_14119FFD0(bones, 0, sizeof(matrix3x4_t*) * studio->header->boneCount);
    matrix3x4_t* transforms = reinterpret_cast<matrix3x4_t*>(reinterpret_cast<byte*>(cache) + cache->matrixOffset);
    short* indices = reinterpret_cast<short*>(reinterpret_cast<byte*>(cache->indices) + cache->indexOffset);
    u16 count = cache->count;
    for (int i = 0; i < count; ++i)
        bones[*indices++] = transforms++;
    float scale = self->scale;
    bool hit = Clip_1401D5230(ray, studio, set, bones, mask, GetTransform_140B38600(self), scale, trace,
                        mask & 0x8000 ? Filter_140B4D210 : nullptr);
    if (hit)
    {
        Hitbox* boxes = reinterpret_cast<Hitbox*>(reinterpret_cast<byte*>(set) + set->offset);
        Bone* description = reinterpret_cast<Bone*>(reinterpret_cast<byte*>(studio->header) + studio->header->boneOffset);
        Bone& bone = description[boxes[trace->hitbox].bone];
        trace->flags = 0x8000;
        trace->surface = "**studio**";
        trace->material = bone.material;
    }
    // The trace records the hit. The return value indicates that hitboxes were tested.
    return true;
}
