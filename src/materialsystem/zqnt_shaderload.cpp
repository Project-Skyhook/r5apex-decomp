#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct FileAccess
{
    void** methods;
};
struct FileSystem
{
    void** methods;
    FileAccess files;
};
struct Array
{
    u64* values;
    s64 capacity;
    s64 growth;
    int size;
};
struct ShaderFile
{
    u32 unused;
    u32 version;
    u8 metadata[0x10];
    int stageCount;
    u8 reserved[0x64];
    Array stages;
    Array parameters;
};
struct Allocator
{
    void** methods;
};

extern "C" FileSystem* g_FileSystem_14D40B390;
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void Vector_InsertRaw64(Array*, int, int);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

FORCEINLINE void* Open(const char* name, int flags)
{
    auto* fs = &g_FileSystem_14D40B390->files;
    return reinterpret_cast<void* (*)(FileAccess*, const char*, const char*, const char*, int)>(fs->methods[2])(
        fs, name, "rb", "PLATFORM", flags);
}

FORCEINLINE void Read(void* destination, size_t bytes, void* handle)
{
    auto* fs = &g_FileSystem_14D40B390->files;
    reinterpret_cast<void (*)(FileAccess*, void*, size_t, void*)>(fs->methods[0])(fs, destination, bytes, handle);
}

FORCEINLINE void Close(void* handle)
{
    auto* fs = &g_FileSystem_14D40B390->files;
    reinterpret_cast<void (*)(FileAccess*, void*)>(fs->methods[3])(fs, handle);
}

FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
        g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
    return allocator;
}
}

// @decomp va=0x140417300 symbol=LoadShaderFile_140417300 status=cleaned name=LoadShaderFile subsys=rendering
extern "C" DECOMP_NOINLINE void* LoadShaderFile_140417300(const char* name, ShaderFile* shader)
{
    void* file = Open(name, 0);
    if (!file)
        return nullptr;

    Read(&shader->version, 28, file);
    if (shader->version != 6)
    {
        Close(file);
        return nullptr;
    }

    if (shader->stages.size < shader->stageCount)
        Vector_InsertRaw64(&shader->stages, shader->stages.size, shader->stageCount - shader->stages.size);
    Read(shader->stages.values, static_cast<u64>(static_cast<u32>(shader->stageCount)) * 8, file);
    int parameterCount;
    Read(&parameterCount, sizeof(parameterCount), file);
    // Include the 28-byte header and the parameter count stored after the stages.
    const u32 bytes = (_mm_cvtsi128_si32(_mm_cvtsi32_si128(shader->stageCount + parameterCount))) * 8 + 32;
    Close(file);
    file = Open(name, 4);

    auto* allocator = GetAllocator();
    auto* storage = reinterpret_cast<u64* (*)(Allocator*, size_t)>(allocator->methods[1])(allocator, bytes);
    Read(storage, bytes, file);
    if (parameterCount)
    {
        if (shader->parameters.size < parameterCount)
            Vector_InsertRaw64(&shader->parameters, shader->parameters.size, _mm_cvtsi128_si32(_mm_cvtsi32_si128(parameterCount - shader->parameters.size)));
        Copy_14119E100(shader->parameters.values, storage + static_cast<u32>(shader->stageCount) + 4,
            static_cast<u64>(static_cast<u32>(parameterCount)) * 8);
    }
    allocator = GetAllocator();
    reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, storage);
    return file;
}
