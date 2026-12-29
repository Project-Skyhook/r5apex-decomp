// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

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
