// @decomp-ltcg
#include "tier0/memalloc.h"
#include "movie_material_list.h"

namespace
{
struct Track
{
    int state;
    void* key;
    byte pad10[0x20];
    void* owner;
};

struct BikSystem
{
    struct Methods
    {
        void* reserved[16];
        u16 (*Find)(BikSystem*, void*);
    }* methods;
    byte pad08[0x30];
    List tracks;
};

extern "C" u16 TreeNewNode_1402B32C0(List*);
extern "C" void BikMaterial_SetParams(Track*);
extern "C" void Bik_SetSoundVolumes(Track*);

}

// @decomp va=0x1402b0d20 symbol=CBik_SetTrackOwner status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE u16 CBik_SetTrackOwner(BikSystem* self, void* owner, void* key)
{
    u16 existing = self->methods->Find(self, key);
    List* list = &self->tracks;
    if (existing == 0xffff)
    {
        u16 index = LinkMovieSlot(list, TreeNewNode_1402B32C0(list));
        auto* track = static_cast<Track*>(MemAlloc_Get()->AllocImpl(sizeof(Track)));
        if (track)
        {
            track->owner = owner;
            track->key = key;
            track->state = -1;
            BikMaterial_SetParams(track);
        }
        else
            track = nullptr;
        list->nodes[index].item = track;
        return index;
    }
    auto* track = static_cast<Track*>(list->nodes[existing].item);
    if (track->state >= 0)
        BikMaterial_SetParams(track);
    track->owner = owner;
    if (track->state >= 0)
        Bik_SetSoundVolumes(track);
    else
        BikMaterial_SetParams(track);
    return existing;
}
