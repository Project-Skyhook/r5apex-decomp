#pragma once
#include "tier1/utlvector.h"
#include <string.h>
#include <intrin.h>

namespace DataMapStorage
{
struct Names;
extern "C" void PhysPtrVector_Dtor(Names* names);
extern "C" void AppendName_1401B4AA0(CUtlVector<char*>* list, char** name);

extern "C" Names* InitTextSource(Names* names, const char* className);
extern "C" char* CreateDataMapName(Names* names, const char* suffix);

// Keep the write cursor separate from the pointer passed to the vector.
FORCEINLINE char* WriteCursor(char* value)
{
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(value), &address);
    return reinterpret_cast<char*>(address);
}

struct Names
{
    const char* className;
    u64 length;
    CUtlVector<char*> entries;

    FORCEINLINE ~Names() { PhysPtrVector_Dtor(this); }

    template<bool UseCursor = false, bool Ordered = false, size_t N>
    FORCEINLINE const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        value = static_cast<char*>(g_pMemAlloc_14D40B538->AllocImpl(size));
        char* out = UseCursor ? WriteCursor(value) : value;
        strcpy(out, className);
        if (Ordered)
            _ReadWriteBarrier();
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

struct DynamicNames : Names
{
    FORCEINLINE explicit DynamicNames(const char* name) { InitTextSource(this, name); }
    FORCEINLINE const char* Get(const char* suffix) { return CreateDataMapName(this, suffix); }
};

static_assert(sizeof(DynamicNames) == sizeof(Names), "Data map name storage");
static_assert(sizeof(Names) == 0x30, "Data map names");
static_assert(offsetof(Names, entries) == 0x10, "Data map name vector");
}
