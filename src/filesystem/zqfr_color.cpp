// Material system: allocates a color-lookup table slot and registers its pixel data.
#include "tier0/platform.h"

namespace
{
struct Lookup
{
    char name[32];
    float weight;
    int flags;
    short texture;
    short reserved;
};
struct LookupTable
{
    void* methods;
    int active[32];
    Lookup entries[32];
};
struct TextureSlot
{
    byte pad[0x4e];
    u16 flags;
    byte tail[8];
};
struct Source
{
    void* data;
    unsigned rowPitch;
    unsigned slicePitch;
};
struct Pixels
{
    unsigned count;
    unsigned data[33 * 33 * 33];
};
extern "C" LookupTable g_Lookups_14C199FC0;
extern "C" short g_TextureBase_141322F68;
extern "C" TextureSlot** g_TexturePages_167200588;
extern "C" int g_Allocations_14D403070;
extern "C" byte g_Pool_14171C180[];
extern "C" void (*g_Release_14171C188)(void*, void*);
extern "C" void CopyName_1401F9C10(char*, const char*, int);
extern "C" void ReleaseLookup_1403AA690(Lookup*);
extern "C" void V_FileBase_14047CF50(const char*, char*, int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void ReserveLookupTexture_140412D40(short*, int);
extern "C" void CreateLookupTexture_1404126D0(u16, int, int, int, int, int, int, int, int, const Source*, int, const char*, u8);
extern "C" void BindColorLookupTextures_1403AA780();

__forceinline short ReserveTexture()
{
    short texture;
    ReserveLookupTexture_140412D40(&texture, 1);
    return texture;
}
}

// @decomp va=0x1403aa890 symbol=AllocateColorLookup status=cleaned name=AllocateColorLookup subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void AllocateColorLookup(int id, const char* name, Pixels* pixels)
{
    u64 slot = 0;
    for (; slot != 32; ++slot)
    {
        if (!g_Lookups_14C199FC0.active[slot])
        {
            g_Lookups_14C199FC0.active[slot] = id;
            break;
        }
    }
    auto& lookup = g_Lookups_14C199FC0.entries[slot];
    CopyName_1401F9C10(lookup.name, name, sizeof(lookup.name));
    lookup.weight = 1.0f;
    lookup.flags = 0;
    lookup.texture = 0;
    if (pixels)
    {
        ReleaseLookup_1403AA690(&lookup);
        char base[260];
        char label[128];
        V_FileBase_14047CF50(lookup.name, base, sizeof(base));
        Format_14047CBE0(label, sizeof(label), "ColorCorrection (%s)", base);
        ++g_Allocations_14D403070;
        Source source = {};
        source.data = pixels->data;
        source.rowPitch = 132;
        source.slicePitch = 4356;
        const short texture = ReserveTexture();
        CreateLookupTexture_1404126D0(texture, 33, 33, 33, 36, 1, 0, 1, 0x10000000, &source, 36, label, 10);
        lookup.texture = texture;
        u64 index = unsigned(texture - g_TextureBase_141322F68);
        auto& flags = g_TexturePages_167200588[index >> 7][index & 127].flags;
        flags &= ~2;
        flags |= 1;
        g_Release_14171C188(g_Pool_14171C180, pixels);
    }
    BindColorLookupTextures_1403AA780();
}

