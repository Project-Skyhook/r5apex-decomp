// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <cstring>
#include <new>

// --- Merged from zqfr_cpu_level.cpp ---
namespace src_m0 {
// Selects the matching CPU Level KeyValues preset from logical/physical core counts and clock speed.

struct CpuLevelKey
{
    byte reserved[48];
    CpuLevelKey* peer;
    CpuLevelKey* child;
};
struct CpuInfo
{
    byte reserved[5];
    byte logical;
    byte physical;
    __int64 frequency;
};
extern "C" {
CpuInfo* GetCpuInfo_140463890();
CpuLevelKey* FindKey_1404744E0(CpuLevelKey*, const char*, bool);
const char* GetString_140474AE0(CpuLevelKey*, const char*, const char*);
int KeyValues_GetInt(CpuLevelKey*, const char*, int);
void KV_CopySubkeyStrings(CpuLevelKey*, CpuLevelKey*);
}

static FORCEINLINE bool IsCpuLevel(CpuLevelKey* key)
{
    __int64 count = 9;
    const char* match = "CPU Level";
    CpuLevelKey* node = FindKey_1404744E0(key, "name", false);
    node = reinterpret_cast<CpuLevelKey*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)node)));
    const char* name = GetString_140474AE0(node, nullptr, "");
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

// @decomp va=0x140366020 symbol=SelectCpuLevel_140366020 status=cleaned name=SelectCpuLevel subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SelectCpuLevel_140366020(CpuLevelKey* settings, CpuLevelKey* output)
{
    CpuInfo* info = GetCpuInfo_140463890();
    CpuLevelKey* best = nullptr;
    int bestLevel = 0;
    int logical = info->logical;
    int physical = info->physical;
    int mhz = int(info->frequency / 1000000);
    for (CpuLevelKey* key = settings ? settings->child : nullptr; key; key = key->peer)
    {
        if (!IsCpuLevel(key)) continue;
        CpuLevelKey* minLog = FindKey_1404744E0(key, "min_log_processor_count", false);
        CpuLevelKey* maxLog = FindKey_1404744E0(key, "max_log_processor_count", false);
        CpuLevelKey* minPhys = FindKey_1404744E0(key, "min_phys_processor_count", false);
        CpuLevelKey* maxPhys = FindKey_1404744E0(key, "max_phys_processor_count", false);
        CpuLevelKey* minClock = FindKey_1404744E0(key, "min_clockspeed", false);
        CpuLevelKey* maxClock = FindKey_1404744E0(key, "max_clockspeed", false);
        CpuLevelKey* level = FindKey_1404744E0(key, "cpu_level", false);
        if (!minLog || !maxLog || !minPhys || !maxPhys || !minClock || !maxClock || !level) continue;
        if (KeyValues_GetInt(minLog, nullptr, 0) > logical || logical > KeyValues_GetInt(maxLog, nullptr, 0) ||
            KeyValues_GetInt(minPhys, nullptr, 0) > physical || physical > KeyValues_GetInt(maxPhys, nullptr, 0) ||
            KeyValues_GetInt(minClock, nullptr, 0) > mhz || mhz > KeyValues_GetInt(maxClock, nullptr, 0)) continue;
        int value = KeyValues_GetInt(level, nullptr, 0);
        if (value >= bestLevel)
        {
            best = key;
            bestLevel = value;
        }
    }
    if (best) KV_CopySubkeyStrings(best, output);
}
} // namespace src_m0

// --- Merged from zqfr_cursor.cpp ---
namespace src_m1 {
namespace
{
struct Node { u16 left, right, parent, tag; int key; };
struct Table
{
    void* reserved;
    Node* nodes;
    byte pad[16];
    u16 root;
    byte pad2[14];
    bool insensitive;
    u16 hash;
    const char* search;
};
struct Cursors
{
    void** data;
    byte pad[16];
    int count;
    int reserved;
};
struct Input
{
    byte pad[0x1840];
    Cursors cursors;
    Table paths;
};
static_assert(offsetof(Input, paths) == offsetof(Input, cursors) + sizeof(Cursors), "Symbol table follows cursor storage");
struct Files
{
    struct Methods
    {
        void* slots[17];
        void (*Resolve)(Files*, const char*, const char*, char*, size_t, int, void*);
        void* pad[30];
        void (*Cache)(Files*, const char*);
    }* methods;
};
extern "C" {
extern Files* g_Files_14D40B390;
void NormalizeCase_1411C1878(char*);
u16 HashFold_140472550(const char*);
u16 Hash_140472500(const char*);
bool Less_14047FF00(Table*, const int*, const int*);
Node* RBTree_Links_140481fc0(Table*, u16);
u16* Insert_140480280(Table*, u16*, const char*);
void Grow_140226BF0(Cursors*, int, int);
__declspec(dllimport) void* LoadCursorFromFileA(const char*);
}
}

// @decomp va=0x1403a11e0 symbol=LoadFileCursor_1403A11E0 status=cleaned name=LoadFileCursor subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* LoadFileCursor_1403A11E0(Input* self, const char* file, const char* pathId)
{
    if (!g_Files_14D40B390)
        return nullptr;
    char path[512];
    char resolved[512];
    std::strncpy(path, file, sizeof(path));
    path[511] = 0;
    NormalizeCase_1411C1878(path);
    for (char* p = path; *p; ++p)
        if (*p == '/' || *p == '\\')
            *p = '\\';

    Table& table = self->paths;
    table.search = path;
    static_cast<volatile Table&>(table).hash = table.insensitive ? HashFold_140472550(path) : Hash_140472500(path);
    union { int key; u16 id; };
    key = -1;
    u16 index = static_cast<volatile Table&>(table).root;
    while (index != 0xffff)
    {
        Node& node = table.nodes[index];
        if (Less_14047FF00(&table, &key, &node.key))
            index = RBTree_Links_140481fc0(&table, index)->left;
        else if (Less_14047FF00(&table, &node.key, &key))
            index = RBTree_Links_140481fc0(&table, index)->right;
        else
            break;
    }
    table.search = nullptr;
    table.hash = 0;
    if (index != 0xffff)
        return self->cursors.data[index];

    g_Files_14D40B390->methods->Cache(g_Files_14D40B390, path);
    g_Files_14D40B390->methods->Resolve(g_Files_14D40B390, path, pathId, resolved, sizeof(resolved), 0, nullptr);
    void* cursor = LoadCursorFromFileA(resolved);

    // The symbol insertion reuses the lookup key storage.
    ::new (&id) u16;
    u64 addr;
    _addcarry_u64(0, reinterpret_cast<u64>(&self->cursors), sizeof(Cursors), &addr);
    Insert_140480280(reinterpret_cast<Table*>(addr), &id, path);
    int i = id;
    if (self->cursors.count <= i)
    {
        int desired = i + 1;
        if (self->cursors.count < desired)
            Grow_140226BF0(&self->cursors, self->cursors.count, desired - self->cursors.count);
    }
    self->cursors.data[i] = cursor;
    return cursor;
}
} // namespace src_m1

// --- Merged from zqfr_decoder.cpp ---
namespace src_m2 {
// Allocate a decoder and its optional aligned history window.

namespace
{
struct Config
{
    int size;
    int windowBits;
    u32 flags;
    u32 seedSize;
    const byte* seed;
};

extern "C" void ClearTable_14037BF20(void*);
extern "C" void ClearModel_140368B50(void*);

struct Table
{
    byte data[128];
    FORCEINLINE ~Table() { ClearTable_14037BF20(this); }
};

struct Model
{
    byte data[0xa8];
    FORCEINLINE ~Model() { ClearModel_140368B50(this); }
};

struct Decoder
{
    byte pad[0x490];
    Model model;
    u32 windowSize;
    byte* allocation;
    byte* window;
    byte state[0x40];
    Config config;
    byte gap[8];
    Table tablesA[64], tablesB[64], tableC, tablesD[2], tablesE[2], tableF;
    byte tail[0x720];
};

struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" byte* Alloc_14037A640(size_t, int);
extern "C" Decoder* Construct_140379670(void*);
extern "C" void Reset_1403695C0(Decoder*);
}

// @decomp va=0x14036a4d0 symbol=CreateDecoder_14036A4D0 status=cleaned name=CreateDecoder subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Decoder* CreateDecoder_14036A4D0(const Config* config)
{
    if (!config || config->size != sizeof(Config) || config->windowBits < 15 || config->windowBits > 29)
        goto invalid;
    if (config->seedSize)
    {
        if (config->flags & 1)
            goto invalid;
        if (!config->seed || config->seedSize > (1u << config->windowBits))
            goto invalid;
    }

    {
        void* storage = Alloc_14037A640(sizeof(Decoder), 0);
        Decoder* decoder = storage ? Construct_140379670(storage) : nullptr;
        if (!decoder)
            return nullptr;
        decoder->config = *config;
        u32 size;
        byte* window;
        if (decoder->config.flags & 1)
        {
            window = nullptr;
            decoder->allocation = window;
            size = 0;
        }
        else
        {
            size = 1u << decoder->config.windowBits;
            byte* data = Alloc_14037A640(size + 15, 0);
            decoder->allocation = data;
            if (!data)
            {
                decoder->~Decoder();
                if (!(u64(decoder) & 15))
                {
                    if (!g_Allocator_14D40B538)
                        g_Allocator_14D40B538 = GetAllocator_140462930();
                    g_Allocator_14D40B538->Free(decoder);
                }
                return nullptr;
            }
            window = reinterpret_cast<byte*>((u64(data) + 15) & ~15ull);
        }
        decoder->windowSize = size;
        _ReadWriteBarrier();
        decoder->window = window;
        Reset_1403695C0(decoder);
        return decoder;
    }

invalid:
    return nullptr;
}
} // namespace src_m2
