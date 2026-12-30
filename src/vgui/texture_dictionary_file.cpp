// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Entry
{
    byte pad00[0x10];
    void* material;
    byte pad18[0x8];
    u32 hash;
    byte pad24[0x24];
    u64 reserved;
};
struct Dictionary
{
    struct Methods
    {
        void* pad00[3];
        bool (*Valid)(Dictionary*, int);
    }* methods;
    Entry* entries;
};
struct Materials
{
    struct Methods
    {
        void* pad00[103];
        void* (*FindMaterial)(Materials*, const char*, int, int, bool, void*);
    }* methods;
};
extern "C" Materials* g_Materials_14D40B320;
extern "C" u32 HashUnaligned_14046CD70(const char*);
extern "C" u32 HashAligned_14046CD60(const char*);
extern "C" void Entry_SetMaterial_140539A40(Entry*, void*);
}

// @decomp va=0x14053a120 symbol=TextureDictionary_SetFile status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextureDictionary_SetFile(Dictionary* self, int id, const char* name)
{
    if (!self->methods->Valid(self, id))
        return;
    Entry* entry = &self->entries[u16(id)];
    auto hashName = (size_t(name) & 3) ? HashUnaligned_14046CD70 : HashAligned_14046CD60;
    u32 hash = hashName(name);
    if (!entry->material || hash != entry->hash)
    {
        entry->hash = hash;

        auto materials = g_Materials_14D40B320;
        auto material = materials->methods->FindMaterial(materials, name, 0, 4, false, nullptr);
        Entry_SetMaterial_140539A40(entry, material);
    }
}
