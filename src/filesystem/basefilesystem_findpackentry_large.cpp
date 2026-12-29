// Source Engine filesystem: CBaseFileSystem::FindPackEntry implementation.
#include "tier0/platform.h"

struct PackEntry
{
    const char* directory;
    const char* name;
    const char* extension;
    byte pad[56];
};

struct EntryPack
{
    byte pad[0x248];
    PackEntry* entries;
    int id;
};

struct PackLookup
{
    int id;
    PackEntry* entry;
    void* match;
};

extern "C" bool g_PackLookupEnabled_1671061C6;
extern "C" int FormatPath_14047CBE0(char*, int, const char*, ...);
extern "C" void* FindPackFile_140399B40(EntryPack*, const char*);

// @decomp va=0x14037ffa0 symbol=BaseFileSystem_FindPackEntry_14037FFA0 status=cleaned name=CBaseFileSystem::FindPackEntry subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool BaseFileSystem_FindPackEntry_14037FFA0(void*, EntryPack* pack, unsigned index, PackLookup* out)
{
    if (!g_PackLookupEnabled_1671061C6)
        return false;
    auto* entry = &pack->entries[index];
    char path[260];
    FormatPath_14047CBE0(path, sizeof(path), "%s/%s.%s", entry->directory, entry->name, entry->extension);
    path[259] = 0;
    void* found;
    if (!pack->entries)
        found = nullptr;
    else
        found = FindPackFile_140399B40(pack, path);
    if (found)
    {
        out->match = found;
        out->id = pack->id;
        out->entry = entry;
    }
    return found != nullptr;
}
