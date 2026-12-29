// @decomp-flags /Oi-
// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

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
    union { Field* first; u64 enabled; const char* str; double number; };
    Field* next;
};
struct Root { int type; unsigned count; Field** first; };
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
int Compare_1411BE9F4(const char*, const char*);
using Score = float(*)(void*, void*);
using Check = bool(*)(void*, void*);
struct Criterion
{
    const char* name;
    float weights[3];
    Score scores[3];
    Check checks[5];
};
extern Criterion g_Criteria_169666190[100];
extern unsigned g_Count_169648124;
extern byte g_Pool_1657893A8[];
extern const char* g_Weight_1415A2268;
extern const char* g_Distance_1415A2270;
extern const char* g_Range_1415A2278;
extern const char* g_Condition_1415A5F58;
extern const char* g_Filter_1415A5F78;
const char* Intern_14047BDA0(byte*, const char*);
bool Valid_1401B3480(void*, void*);
bool CheckEntity_140F85490(void*, void*);
bool CheckRange_140F85440(void*, void*);
bool CheckLocation_140F854D0(void*, void*);
float Zero_1402DE4E0(void*, void*);
float Weight_140F85340(void*, void*);
float Distance_140F85360(void*, void*);
float Range_140F85400(void*, void*);
}
static FORCEINLINE Field* Find(Field* f, const char* name)
{
    while (f)
    {
        if (!Compare_1411BE9F4(f->name, name))
            return (Field*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)f));
        f = f->next;
    }
    return nullptr;
}

static FORCEINLINE unsigned IndexOf(const char* name)
{
    for (unsigned i = 0; i < g_Count_169648124; ++i)
        if (g_Criteria_169666190[i].name == name)
            return i;
    return ~0u;
}

static DECOMP_NOINLINE Root* ReadManifest_140446F20(const char* name, byte* data, int type, void*, unsigned** indices)
{
    return ParseDocument(name, data, type, indices);
}

}
extern "C" __declspec(dllexport) Root* ParseLocationDocument(const char* name, byte* data, int type, unsigned** indices)
{
    return ReadManifest_140446F20(name, data, type, nullptr, indices);
}

// @decomp va=0x140f85900 symbol=ReadCriteria_140F85900 status=cleaned name=AILocationScoring_ParseFile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ReadCriteria_140F85900()
{
    const char* path = "scripts/aisettings/location_scoring_criteria.rson";
    const char* func = "AILocationScoring_ParseFile";
    memset(g_Criteria_169666190, 0, sizeof(g_Criteria_169666190));
    g_Count_169648124 = 0;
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
    if (!methods->Read(fs, path, nullptr, &buffer, 0, 0, nullptr))
    {
        Error_140464C60("%s - Could not load %s", func, path);
        return;
    }

    Root* root = ReadManifest_140446F20(path, buffer.data, 0x1004, nullptr, nullptr);
    if (root && root->type == 0x1008)
    {
        for (unsigned i = 0; i < root->count; ++i)
        {
            Field* entry = root->first[i];
            Field* f = Find(entry, "name");
            if (!f || !*f->str)
                continue;
            if (i >= 100)
                break;

            Criterion& item = g_Criteria_169666190[i];
            const char* name = f->str;
            const char* registered;
            if (name)
            {
                registered = Intern_14047BDA0(g_Pool_1657893A8, name);
                if (!registered || !*registered)
                    registered = nullptr;
                _ReadBarrier();
            }
            else
            {
                registered = nullptr;
            }
            item.name = registered;
            item.scores[0] = Zero_1402DE4E0;
            item.scores[1] = Zero_1402DE4E0;
            item.scores[2] = Zero_1402DE4E0;
            item.checks[0] = Valid_1401B3480;
            item.checks[2] = Valid_1401B3480;
            item.checks[3] = Valid_1401B3480;
            item.checks[4] = Valid_1401B3480;
            item.checks[1] = CheckEntity_140F85490;
            if (IndexOf(item.name) != ~0u)
                continue;

            if (Field* attr = Find(entry, g_Weight_1415A2268))
            {
                item.weights[0] = (float)attr->number;
                static_cast<volatile Criterion&>(item).scores[0] = Weight_140F85340;
            }
            if (Field* attr = Find(entry, g_Distance_1415A2270))
            {
                item.weights[1] = (float)attr->number;
                static_cast<volatile Criterion&>(item).scores[1] = Distance_140F85360;
            }
            if (Field* attr = Find(entry, g_Range_1415A2278))
            {
                item.weights[2] = (float)attr->number;
                static_cast<volatile Criterion&>(item).scores[2] = Range_140F85400;
            }
            if (Field* attr = Find(entry, g_Condition_1415A5F58))
                if (attr->enabled)
                    item.checks[0] = CheckRange_140F85440;
            if (Field* attr = Find(entry, g_Filter_1415A5F78))
                if (attr->enabled)
                    item.checks[4] = CheckLocation_140F854D0;
            ++g_Count_169648124;
        }
    }
    else
    {
        Error_140464C60("%s - Invalid data in '%s' Should be an array of objects", func, path);
    }
    if (root)
    {
        FreeValue_140444890(root, &g_Pool_14171C180);
        g_Pool_14171C180.release(&g_Pool_14171C180, root);
    }
    buffer.get = 0;
    buffer.put = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.error = 0;
    if (buffer.grow >= 0)
    {
        if (buffer.data)
        {
            Memory()->Free(buffer.data);
            buffer.data = nullptr;
        }
        buffer.capacity = 0;
    }
}
