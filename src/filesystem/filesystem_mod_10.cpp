// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

// --- Merged from zqfr_sort_words.cpp ---
namespace src_m0 {
// Filesystem: sorts word/entry pairs into an output buffer.

namespace
{
struct SortEntry
{
    u16 key;
    u16 value;
};

static FORCEINLINE void CountKey(u32* counts, u32 key)
{
    ++counts[key & 255];
    ++counts[256 + ((key >> 8) & 255)];
}
}

// @decomp va=0x14037a750 symbol=SortPairs_14037A750 status=cleaned name=SortPairs subsys=files_and_rpak
extern "C" DECOMP_NOINLINE SortEntry* SortPairs_14037A750(u32 count, SortEntry* input, SortEntry* output)
{
    u32 counts[512];
    memset(counts, 0, sizeof(counts));
    const SortEntry* current = input;
    const SortEntry* end = input + (count & ~1u);
    for (; current != end; current += 2)
    {
        u32 first = current[0].key;
        u32 second = current[1].key;
        CountKey(counts, first);
        CountKey(counts, second);
    }
    if (count & 1)
        CountKey(counts, current->key);

    u32 passes = counts[256] == count ? 1 : 2;
    for (u32 pass = 0; pass < passes; ++pass)
    {
        u32 offsets[256];
        const u32* histogram = counts + (pass << 8);
        u32 sum = 0;
        for (u32 i = 0; i < 256; i += 64)
        {
#define PREFIX(idx) offsets[idx] = sum; sum += histogram[idx]
#define PREFIX8(idx) PREFIX(idx); PREFIX(idx + 1); PREFIX(idx + 2); PREFIX(idx + 3); \
                     PREFIX(idx + 4); PREFIX(idx + 5); PREFIX(idx + 6); PREFIX(idx + 7)
            PREFIX8(i);
            PREFIX8(i + 8);
            PREFIX8(i + 16);
            PREFIX8(i + 24);
            PREFIX8(i + 32);
            PREFIX8(i + 40);
            PREFIX8(i + 48);
            PREFIX8(i + 56);
#undef PREFIX8
#undef PREFIX
        }

        u32 shift = pass << 3;
        current = input;
        u64 limit;
        _addcarry_u64(0, u64(input), u64(count & ~1u) * sizeof(SortEntry), &limit);
        end = reinterpret_cast<SortEntry*>(limit);
        for (; current != end; current += 2)
        {
            u32 key1 = current[0].key;
            u32 key2 = current[1].key;
            u32 a = (pass ? key1 >> 8 : key1) & 255;
            u32 b = (pass ? key2 >> 8 : key2) & 255;
            if (a == b)
            {
                u32 index = offsets[a];
                offsets[a] += 2;
                output[index] = current[0];
                output[index + 1] = current[1];
            }
            else
            {
                u32 x = offsets[a]++;
                u32 y = offsets[b]++;
                output[x] = current[0];
                output[y] = current[1];
            }
        }
        if (count & 1)
        {
            u32 bucket = (u64(current->key) >> u8(shift)) & 255;
            u32 index = offsets[bucket]++;
            output[index] = *current;
        }
        SortEntry* swap = input;
        input = output;
        output = swap;
    }
    u64 result;
    _addcarry_u64(0, u64(input), 0, &result);
    return reinterpret_cast<SortEntry*>(result);
}
} // namespace src_m0

// --- Merged from zqfr_storage.cpp ---
namespace src_m1 {
// Filesystem: vector initialization, aligned release, and TLS depth pop helpers.

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

struct Vector
{
    u16* data;
    ptrdiff_t capacity;
    ptrdiff_t grow;
    int count;
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(u32);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(u32, void*);
extern "C" u32 g_FileDepthSlot_1635A3F8C;
}

// @decomp va=0x1403a6a70 symbol=FileVector_Init16 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Vector* FileVector_Init16(Vector* self, int grow, int capacity)
{
    self->data = nullptr;
    self->capacity = capacity;
    self->grow = grow;
    if (capacity)
    {
        size_t bytes = sizeof(u16) * self->capacity;
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateGlobalMemAlloc();
        self->data = static_cast<u16*>(g_Allocator_14D40B538->Alloc(bytes));
    }
    self->count = 0;
    return self;
}

// @decomp va=0x140368c10 symbol=File_ReleaseAligned status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void File_ReleaseAligned(void** self)
{
    void* data = self[0];
    if (data)
    {
        if (!(reinterpret_cast<u64>(data) & 15))
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateGlobalMemAlloc();
            g_Allocator_14D40B538->Free(data);
        }
        self[0] = nullptr;
        self[1] = nullptr;
    }
}

// @decomp va=0x14039a300 symbol=File_PopThreadDepth status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int File_PopThreadDepth(void* slot)
{
    int depth = g_FileDepthSlot_1635A3F8C != ~0u ? int(reinterpret_cast<s64>(TlsGetValue(g_FileDepthSlot_1635A3F8C))) : 0;
    slot = nullptr;
    *reinterpret_cast<int*>(&slot) = depth - 1;
    if (g_FileDepthSlot_1635A3F8C != ~0u)
        TlsSetValue(g_FileDepthSlot_1635A3F8C, slot);
    return depth;
}
} // namespace src_m1

// --- Merged from zqfr_tool_texture.cpp ---
namespace src_m2 {
// Material system: resolves the tool texture name for a material.

namespace
{
struct Parameter
{
    u16 id;
    u16 offset;
    u8 type;
    signed char flags;
};

struct Material
{
    u8 reserved[0x1c];
    u16 name;
    byte pad1e[8];
    u8 state;
    u8 padding[0x11];
    Parameter* parameters;
    u8* data[2];
    u16 count;
    byte pad52[0xbe];
    void* texture;
};

extern "C" bool LoadVars_1403AD7E0(Material*, void*, void*, void*);

static FORCEINLINE void Prepare(Material* self)
{
    if (!(self->state & 0x18))
        LoadVars_1403AD7E0(self, nullptr, nullptr, nullptr);
}

extern "C" u16 Lookup_1403DB220(const char*);
extern "C" const u8 g_Compatible_14130A0D0[10][10];

extern "C" bool HasFlag_1403AE6E0(Material*, const char*);
extern "C" const char* GetString_1403B0910(Material*, u16);
extern "C" void InitializeSymbols_14047FDC0();
extern "C" void* g_SymbolTable_14D40E7D0;
extern "C" const char* GetSymbol_14033D690(void*, u16*);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" char g_TextureName_1699EED50[256];

static FORCEINLINE u16 Find(Material* self)
{
    int types[] = {7, 8};
    Prepare(self);
    u16 id = Lookup_1403DB220("$baseTexture");
    if (id != 0xffff)
    {
        for (size_t i = 0; i < self->count; ++i)
        {
            if (self->parameters[i].id != id)
                continue;
            int type = self->parameters[i].type;
            for (ptrdiff_t j = 0; j < 2; ++j)
                if (type == types[j])
                    return u16(i);
            for (ptrdiff_t j = 0; j < 2; ++j)
                if (g_Compatible_14130A0D0[types[j]][type])
                    return u16(i);
            break;
        }
    }
    return 0xffff;
}
}

// @decomp va=0x1403ae080 symbol=Material_ToolTexture_1403AE080 status=cleaned name=Material_ToolTexture subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* Material_ToolTexture_1403AE080(Material* self)
{
    Prepare(self);
    if (HasFlag_1403AE6E0(self, "%noToolTexture"))
        goto fail;
    {
        short index = Find(self);
        const char* name;
        if (index != -1)
            name = GetString_1403B0910(self, index);
        else
        {
            u16 symbol = self->name;
            InitializeSymbols_14047FDC0();
            name = GetSymbol_14033D690(g_SymbolTable_14D40E7D0, &symbol);
        }
        if (!name || !strcmp(name, "(null)") || ptrdiff_t(strlen(name)) >= 251)
            goto fail;
        byte flags;
        _addcarry_u8(0, self->state >> 7, 0, &flags);
        Format_14047CBE0(g_TextureName_1699EED50, 256, (flags & 1) ? "%s.vtf" : "materials/%s.vtf", name);
        return g_TextureName_1699EED50;
    }
fail:
    return nullptr;
}
} // namespace src_m2
