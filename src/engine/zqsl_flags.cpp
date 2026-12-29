// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Buffer
{
    ~Buffer();
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

FORCEINLINE Buffer::~Buffer()
{
    if (grow >= 0 && data)
        Memory()->Free(data);
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};

struct Field
{
    const char* name;
    int type;
    unsigned count;
    union { Field* first; u64 enabled; };
    Field* next;
};
struct Root { int type; unsigned count; Field* first; };
struct Pool
{
    void* allocate;
    void (*release)(Pool*, Root*);
};
extern "C" {
extern Pool g_Pool_14171C180;
extern FileSystem* g_FS_14D40B390;
void FreeValue_140444890(Root*, Pool*);
void Error_140464C60(const char*, ...);
Root* ParseDocument(const char*, byte*, int, unsigned**);
size_t FormatCount_260_140362AA0(char*, const char*, ...);
unsigned HashAligned_14046CD60(const char*);
unsigned HashUnaligned_14046CD70(const char*);
void InitSharedString_140270470(char**, const char*);
struct Setting { char* name; int value; };
Setting* InsertFlag(unsigned*, char**);
}
static DECOMP_NOINLINE Root* ReadManifest_140446F20(const char* name, byte* data, int type, void*, unsigned** indices)
{
    return ParseDocument(name, data, type, indices);
}

static DECOMP_NOINLINE Setting* SetFlag_140459940(void*, unsigned* hash, char** name)
{
    return InsertFlag(hash, name);
}
}

extern "C" __declspec(dllexport) Root* ParseFlagDocument(const char* name, byte* data, int type, unsigned** indices)
{
    return ReadManifest_140446F20(name, data, type, nullptr, indices);
}

// @decomp va=0x140458d50 symbol=LoadFlagSet_140458D50 status=cleaned name=LoadFlagSet subsys=engine_core
extern "C" DECOMP_NOINLINE void LoadFlagSet_140458D50(const char* file)
{
    char filename[260];
    FormatCount_260_140362AA0(filename, "%s%s%s", "resource\\dfs\\", file, ".flagset");
    alignas(16) Buffer buffer;
    buffer.grow = 0;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.flags = 0;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = g_FS_14D40B390 + 1;
    auto* methods = fs->table;
    if (!methods->Read(fs, filename, nullptr, &buffer, 0, 0, nullptr))
    {
        Error_140464C60("DFS_SetFlagsFromFlagsetFile: Could not load file '%s'.\n", filename);
        return;
    }

    Root* root = ReadManifest_140446F20("resource\\dfs\\featureFlags.rson", buffer.data, 8, nullptr, nullptr);
    if (!root)
    {
        Error_140464C60("DFS_SetFlagsFromFlagsetFile: Failure parsing file '%s'.\n", filename);
        return;
    }

    for (Field* entry = root->first->first; entry; entry = entry->next)
    {
        const char* key = entry->name;
        auto hashFn = ((u64)key & 3) ? HashUnaligned_14046CD70 : HashAligned_14046CD60;
        unsigned hash = hashFn(key);
        char* name;
        InitSharedString_140270470(&name, key);
        Setting* setting = SetFlag_140459940(nullptr, &hash, &name);
        setting->value = entry->enabled ? 1 : 2;
    }
    FreeValue_140444890(root, &g_Pool_14171C180);
    g_Pool_14171C180.release(&g_Pool_14171C180, root);
}
