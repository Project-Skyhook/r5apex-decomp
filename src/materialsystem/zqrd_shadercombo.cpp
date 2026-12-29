#include "tier0/platform.h"
#include <string.h>

namespace
{
struct DictionaryEntry { u32 combo, position; };
struct FileRecord
{
    u16 id, filename;
    int version;
    int size;
    int count;
    u32 flags;
    int unused;
    int entries;
    int reserved;
    int type;
    byte padding[0x5c];
    DictionaryEntry* offsets;
    byte pad[0x18];
    DictionaryEntry* aliases;
    byte tail[0x10];
    int aliasCount;
    byte end[12];
};
struct Shader
{
    u16 file, count;
    u32 combination;
    void* blocks;
    u16 flags;
};
struct Symbol { byte reserved[8]; u16 page, offset; };
struct FileSystem
{
    struct Methods
    {
        void* slots[70];
        void* (*Alloc)(FileSystem*, void*, size_t, u32);
        void (*Free)(FileSystem*, void*);
    }* methods;
    struct Reader
    {
        struct Methods
        {
            ptrdiff_t (*Read)(Reader*, void*, size_t, void*);
            void* unused;
            void* (*Open)(Reader*, const char*, const char*, const char*, int);
            void (*Close)(Reader*, void*);
            void (*Seek)(Reader*, void*, u32, int);
        }* methods;
    } io;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" FileSystem* g_FS_14D40B390;
extern "C" FileRecord** g_Pages_163F152F0;
extern "C" u64 g_Meta_163F152FC;
extern "C" Symbol* g_Names_163F15320;
extern "C" const char** g_Strings_163F15358;
extern "C" byte g_Symbols_163F15318[];
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void* OpenShader_140417300(const char*, FileRecord*);
extern "C" u16* Intern_140480280(void*, u16*, const char*);
extern "C" bool ReadShader_140417510(Shader*, void*);

static FORCEINLINE FileRecord* GetFile(u64 index)
{
    const u64 meta = g_Meta_163F152FC;
    const int shift = static_cast<s32>(meta) >> 27;
    const s64 mask = static_cast<s64>(static_cast<s32>(static_cast<u32>(meta) << 5)) >> 5;
    return &g_Pages_163F152F0[index >> shift][static_cast<u64>(mask) & index];
}

static FORCEINLINE int Find(DictionaryEntry* entries, int count, u32 combo)
{
    int lo = 1;
    int hi = count;
    while (hi >= lo)
    {
        int mid = (lo + hi) / 2;
        if (combo < entries[mid - 1].combo)
            hi = mid - 1;
        else if (combo > entries[mid - 1].combo)
            lo = mid + 1;
        else
            return mid - 1;
    }
    return -1;
}
}

// @decomp va=0x140417800 symbol=LoadShaderCombo_140417800 status=cleaned name=LoadShaderCombo subsys=rendering
extern "C" DECOMP_NOINLINE bool LoadShaderCombo_140417800(Shader* shader, const char* name, int type)
{
    FileRecord* file = GetFile(shader->file);
    void* handle;
    if (file->version == 6)
    {
        const char* path;
        if (file->filename == 0xffff)
            path = "";
        else
        {
            Symbol& sym = g_Names_163F15320[file->filename];
            path = g_Strings_163F15358[sym.page] + 18 + sym.offset;
        }
        auto* io = &g_FS_14D40B390->io;
        handle = io->methods->Open(io, path, "rb", "PLATFORM", 0);
        if (!handle)
            return false;
    }
    else
    {
        memset(&file->version, 0, 28);
        char path[260];
        Format_14047CBE0(path, sizeof(path), "shaders\\fxc\\%s.vcs", name);
        handle = OpenShader_140417300(path, file);
        if (!handle)
        {
            shader->flags |= 2;
            return false;
        }
        shader->flags |= file->flags;
        u16 symbol;
        file->filename = *Intern_140480280(g_Symbols_163F15318, &symbol, path);
        file->type = type;
    }

    ptrdiff_t count = file->count;
    size_t bytes = count * sizeof(void*);
    if (type == 1)
        bytes = (bytes + count + 7) & ~size_t(7);
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    shader->blocks = g_Allocator_14D40B538->Alloc(bytes);
    memset(shader->blocks, 0, bytes);
    shader->count = count;
    u32 combo = shader->combination / file->count;
    int alias = Find(file->aliases, file->aliasCount, combo);
    if (alias != -1)
        combo = file->aliases[alias].position;
    const int& slot = Find(file->offsets, file->entries, combo);
    if (slot == -1)
    {
        auto* io = &g_FS_14D40B390->io;
        io->methods->Close(io, handle);
        shader->flags |= 2;
        return false;
    }
    u32 offset = file->offsets[slot].position;
    size_t size = size_t(file->offsets[slot + 1].position) - offset;
    bool success = false;
    void* buffer = g_FS_14D40B390->methods->Alloc(g_FS_14D40B390, handle, size, offset);
    auto* io = &g_FS_14D40B390->io;
    io->methods->Seek(io, handle, offset, 0);
    io = &g_FS_14D40B390->io;
    if (io->methods->Read(io, buffer, size, handle) > 0)
        success = ReadShader_140417510(shader, buffer);
    g_FS_14D40B390->methods->Free(g_FS_14D40B390, buffer);
    io = &g_FS_14D40B390->io;
    io->methods->Close(io, handle);
    if (!success)
        shader->flags |= 2;
    return success;
}
