// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>
#include <malloc.h>

// --- Merged from zqfr_fullpath.cpp ---
namespace src_m0 {
namespace
{
struct FileStat
{
    byte data[48];
};
struct FileSystem
{
    struct Ops
    {
        void* slots[18];
        void (*GetSearchPath)(FileSystem*, const char*, bool, char*, size_t);
        void* reserved[102];
        int (*Stat)(FileSystem*, const char*, FileStat*);
    }* ops;
};
struct Pack
{
    struct Methods
    {
        void* reserved[4];
        bool (*Find)(Pack*, const char*, int*, size_t*, size_t*);
    }* methods;
    byte reserved[0x40];
    const char* name;
    size_t capacity, grow, length;
    bool isMap;
};
struct SearchPath
{
    byte reserved[16];
    u16 symbol;
    byte pad[14];
    Pack* pack;
};
struct alignas(16) Search
{
    int index;
    byte reserved[28];
    int count;
    byte paths[28];
    int visited;
    byte pad[4];
    SearchPath fallback;
    byte rest[0x148 - sizeof(SearchPath)];
    bool active;
};
struct alignas(8) AsyncFile
{
    int handle;
    byte state[68];
};
extern "C" {
void BeginSearch_14037DD80(Search*, void*, const char**, const char*, int);
SearchPath* NextPath_14038BF60(Search*);
void EndSearch_140384B10(Search*);
AsyncFile* OpenAsync_14038B050(FileSystem*, AsyncFile*, const char*);
extern char g_PathSymbols_1635A3C10;
const char* String_14033D690(void*, const u16*);
ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
void Error_140464C60(const char*, ...);
}
static FORCEINLINE const char* PathPointer(const char* text)
{
    __m128i ptr = _mm_cvtsi64_si128(reinterpret_cast<u64>(text));
    return reinterpret_cast<const char*>(_mm_cvtsi128_si64(ptr));
}

static FORCEINLINE void Copy(char* dest, const char* src, ptrdiff_t size)
{
    std::strncpy(dest, src, size);
    if (size > 0)
        dest[size - 1] = 0;
}
static FORCEINLINE void NormalizeSlashes(char* path)
{
    char ch = *path;
    while (ch)
    {
        if (ch == '/' || ch == '\\')
            *path = '\\';
        ch = *++path;
    }
}
}

// @decomp va=0x14038b1d0 symbol=RelativePathToFullPath_14038B1D0 status=cleaned name=CBaseFileSystem::vfunc_17 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE char* RelativePathToFullPath_14038B1D0(FileSystem* fs, const char* name, const char* pathID, char* out, ptrdiff_t size, int mode, int* flags)
{
    if (flags)
        *flags = 0;
    Copy(out, name, size);

    struct { Search search; FileStat stat; AsyncFile file; } work;
    Search& search = work.search;
    BeginSearch_14037DD80(&search, fs, &name, pathID, mode ? mode : 1);
    char* result = nullptr;
    char path[512];
    SearchPath* current;
    if (search.count)
    {
        search.visited = 0;
        search.index = -1;
        search.active = false;
        current = NextPath_14038BF60(&search);
        if (!current)
        {
missing:
            // Try an asynchronous file under the mod directory after exhausting the search paths.
            const char* relative = name;
            if (OpenAsync_14038B050(fs, &work.file, relative)->handle != -1)
            {
                fs->ops->GetSearchPath(fs, "MOD", false, path, 260);
                Format_14047CBE0(out, size, "%s%s", path, relative);
                result = out;
            }
            goto done;
        }
    }
    else
        current = &search.fallback;

    do
    {
        Pack* pack = current->pack;
        if (pack)
        {
            int index;
            size_t offset, bytes;
            if (pack->methods->Find(pack, name, &index, &offset, &bytes))
            {
                if (flags)
                {
                    int bits = *flags;
                    if (pack->isMap)
                        bits |= 2;
                    else
                        bits |= 1;
                    *flags = bits;
                }
                const char* packName = "";
                if (pack->length)
                    packName = pack->name;
                Copy(out, packName, size);
                ptrdiff_t len = std::strlen(out);
                if (len > 0 && out[len - 1] != '\\' && out[len - 1] != '/')
                {
                    if (len + 1 >= size - ptrdiff_t(std::strlen(PathPointer(out))))
                        Error_140464C60("V_AppendSlash: ran out of space on %s.", out);
                    out[len] = '\\';
                    out[len + 1] = 0;
                }
                ptrdiff_t used = std::strlen(out);
                Copy(out + used, name, size - used);
                goto found;
            }
        }
        else
        {
            u16 symbol = current->symbol;
            const char* directory = String_14033D690(&g_PathSymbols_1635A3C10, &symbol);
            u64 addr;
            _addcarry_u64(0, reinterpret_cast<u64>(name), 0, &addr);
            Format_14047CBE0(path, sizeof(path), "%s%s", PathPointer(directory), reinterpret_cast<const char*>(addr));
            NormalizeSlashes(path);
            if (fs->ops->Stat(fs, path, &work.stat) != -1)
            {
                Copy(out, path, size);
                goto found;
            }
        }
        current = NextPath_14038BF60(&search);
    } while (current);
    goto missing;

found:
    result = out;
done:
    EndSearch_140384B10(&search);
    return result;
}
} // namespace src_m0

// --- Merged from zqfr_hardware.cpp ---
namespace src_m1 {
namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
        void* slots[7];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    const char* narrowValue;
    const wchar_t* wideValue;
    union
    {
        void* data;
        int integer;
        float real;
    };
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE static void operator delete(void* storage)
    {
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, storage);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        child = nullptr;
        peer = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }

    FORCEINLINE ~KeyValues();
};

extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void ClearKeyValues_140473210(KeyValues*);
FORCEINLINE KeyValues::~KeyValues()
{
    ClearKeyValues_140473210(this);
}

struct FileSystem
{
    void** methods;
};
struct Hardware
{
    char path[260];
    char pathId[68];
    KeyValues* output;
    int vendorId, deviceId;
    u64 reserved;
    s64 memory, videoMemory;
};
extern "C" {
extern FileSystem* g_FileSystem_14D40B390;
bool LoadFromFile_140473670(KeyValues*, FileSystem*, const char*, const char*, void*);
const char* GetString_140474AE0(KeyValues*, const char*, const char*);
s64 GetInt64_140474960(KeyValues*, const char*);
float GetFloat_140474A20(KeyValues*, const char*, float);
int KeyValues_GetInt(KeyValues*, const char*, int);
void SelectCpuLevel_140366020(KeyValues*, KeyValues*);
void KV_CopySubkeyStrings(KeyValues*, KeyValues*);
}
template<bool video> static FORCEINLINE bool IsMemorySetting(KeyValues* key)
{
    s64 count = video ? 12 : 13;
    const char* match = video ? "Video Memory" : "System Memory";
    const char* name = GetString_140474AE0(FindKey_1404744E0(key, "name", false), nullptr, "");
    __int64 delta = (__int64)name - (__int64)match;
    do
    {
        char c = match[delta];
        --count;
        if (c != *match) return false;
        if (!c) return true;
        ++match;
    }
    while (count > 0);
    return true;
}


template<bool video>
static FORCEINLINE void SelectMemoryLevel(KeyValues* root, KeyValues* output, s64 memory)
{
    KeyValues* best = nullptr;
    int bestLevel = 0;
    for (KeyValues* key = root->child; key; key = key->peer)
    {
        if (!IsMemorySetting<video>(key))
            continue;
        KeyValues* low = FindKey_1404744E0(key, "min megabytes", false);
        KeyValues* high = FindKey_1404744E0(key, "max megabytes", false);
        KeyValues* level = FindKey_1404744E0(key, video ? "gpu_mem_level" : "mem_level", false);
        if (!low || !high || (video && !level))
            continue;
        s64 minMemory = GetInt64_140474960(low, nullptr);
        s64 maxMemory = GetInt64_140474960(high, nullptr);
        if (minMemory > memory || memory > maxMemory)
            continue;
        int value = KeyValues_GetInt(level, nullptr, 0);
        if (value >= bestLevel)
        {
            best = key;
            bestLevel = value;
        }
    }
    if (best)
        KV_CopySubkeyStrings(best, output);
}

static FORCEINLINE int ReadId(KeyValues* key, const char* name)
{
    KeyValues* id = FindKey_1404744E0(key, name, false);
    if (!id) return -1;
    return int(GetFloat_140474A20(id, nullptr, 0.0f));
}

static FORCEINLINE void SelectGpuLevel(KeyValues* root, KeyValues* output, int vendorId, int deviceId)
{
    KeyValues* best = nullptr;
    int bestLevel = 3;
    for (KeyValues* key = root->child; key; key = key->peer)
    {
        int vendor = ReadId(key, "vendorid");
        int low = ReadId(key, "mindeviceid");
        int high = ReadId(key, "maxdeviceid");
        KeyValues* level = FindKey_1404744E0(key, "gpu_level", false);
        if (vendor == -1 || low == -1 || high == -1 || !level)
            continue;
        if (low > deviceId || deviceId > high || vendorId != vendor)
            continue;
        int value = KeyValues_GetInt(level, nullptr, 0);
        if (value <= bestLevel)
        {
            best = key;
            bestLevel = value;
        }
    }
    if (best)
        KV_CopySubkeyStrings(best, output);
}
}

// @decomp va=0x1403662e0 symbol=LoadHardwareSettings_1403662E0 status=cleaned name=LoadHardwareSettings subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool LoadHardwareSettings_1403662E0(Hardware* self)
{
    FileSystem* fs = g_FileSystem_14D40B390 + 1;
    if (!reinterpret_cast<bool (*)(FileSystem*, const char*, const char*)>(fs->methods[10])(fs, self->path, self->pathId))
        return false;
    KeyValues* keys = new KeyValues("FileKeys");
    if (!keys)
        return false;
    fs = g_FileSystem_14D40B390;
    fs = fs ? fs + 1 : nullptr;
    if (!LoadFromFile_140473670(keys, fs, self->path, self->pathId, nullptr))
    {
        delete keys;
        return false;
    }
    SelectCpuLevel_140366020(keys, self->output);
    SelectMemoryLevel<false>(keys, self->output, self->memory);
    SelectMemoryLevel<true>(keys, self->output, self->videoMemory);
    SelectGpuLevel(keys, self->output, self->vendorId, self->deviceId);
    delete keys;
    return true;
}
} // namespace src_m1

// --- Merged from zqfr_matctor.cpp ---
namespace src_m2 {
namespace
{
struct FreeBlock
{
    FreeBlock* next;
    void* state;
};

struct Pool
{
    int blockSize;
    int blocksPerBlob;
    int growMode;
    int allocated;
    int peak;
    u16 alignment;
    u16 blobs;
    u64 reserved;
    FreeBlock* freeList;
};

extern "C" Pool g_StatePool_14187AB60;
extern "C" void GrowPool_1404795B0(Pool*);
struct Material
{
    void* vtable;
    void* shader;
    void* vars;
    int numVars;
    u16 name, pad;
    int group;
    u16 unused, flags;
    volatile long refs, enumeration;
    int version, alignment;
    struct
    {
        byte data[26];
        bool procedural;
        byte pad[5];
    } params;
    void* texture;
    void* resources;
    struct
    {
        int id;
        byte pad[12];
        void* owned;
        byte rest[104];
    } info;
    FreeBlock* state;
    void* allocation;
    size_t capacity;
    ptrdiff_t growth;
    int count;
    int reserved;
    void* entries;
    float color[3];
    int mode;
    byte tail[16];
    void* config;
};
static_assert(sizeof(Material) == 0x140, "Material size");
extern "C" byte g_MaterialVtable_1413585D8[];
extern "C" void NormalizeCase_1411C1878(char*);
extern "C" void CleanPath_14047D030(const char*, char*, size_t);
extern "C" void SetSymbol_14047FE40(u16*, const char*);
extern "C" void* Clear_14119FFD0(void*, int, size_t);

static FORCEINLINE FreeBlock* Allocate()
{
    Pool& pool = g_StatePool_14187AB60;
    if (pool.blockSize < sizeof(FreeBlock))
        return nullptr;

    FreeBlock* block = pool.freeList;
    if (!block)
    {
        if (!pool.growMode && pool.blobs > 0)
            return nullptr;
        GrowPool_1404795B0(&pool);
        block = pool.freeList;
        if (!block)
            return nullptr;
    }

    ++pool.allocated;
    if (pool.peak <= pool.allocated)
        pool.peak = pool.allocated;
    pool.freeList = block->next;
    return block;
}
}

// @decomp va=0x1403ab5a0 symbol=ConstructMaterial_1403AB5A0 status=cleaned name=ConstructMaterial subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Material* ConstructMaterial_1403AB5A0(void* storage, const char* name, bool procedural, int group, void* data)
{
    auto* self = static_cast<Material*>(storage);
    volatile Material* init = self;
    init->vtable = g_MaterialVtable_1413585D8;
    init->name = 0xffff;
    init->refs = 0;
    init->enumeration = 0;
    init->allocation = nullptr;
    init->capacity = 0;
    init->growth = 0;
    init->count = 0;
    init->color[0] = 0.2f;
    init->color[1] = 0.2f;
    init->color[2] = 0.2f;

    size_t length = std::strlen(name);
    auto* path = static_cast<char*>(_alloca((length + 16) & ~size_t(15)));
    CleanPath_14047D030(name, path, length + 1);
    NormalizeCase_1411C1878(path);
    SetSymbol_14047FE40(&self->name, path);
    self->flags = 0;
    self->vars = nullptr;
    self->version = 0;
    std::memset(&self->params, 0, sizeof(self->params));
    self->params.procedural = procedural;
    _InterlockedExchange(&self->refs, 0);
    (void)self->refs;
    _InterlockedExchange(&self->enumeration, 0);
    (void)self->enumeration;
    self->entries = nullptr;
    self->numVars = 0;
    self->texture = nullptr;
    self->shader = nullptr;
    self->group = group;
    self->config = data;
    if (data)
        self->flags |= 0x40;
    if (path[0] == '/' && path[1] == '/' && path[2] != '/')
        self->flags |= 0x80;
    self->resources = nullptr;
    Clear_14119FFD0(&self->info, 0, sizeof(self->info));
    self->info.owned = nullptr;
    self->info.id = -1;
    // The original constructor assumes the state pool can satisfy this request.
    FreeBlock* state = Allocate();
    std::memset(state, 0, sizeof(FreeBlock));
    self->state = state;
    self->mode = 0;
    return self;
}
} // namespace src_m2
