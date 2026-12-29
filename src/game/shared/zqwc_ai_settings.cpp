// Weapons and combat: loads AI KeyValues settings from disk.
// @decomp-ltcg
#include "tier0/platform.h"

namespace CombatAISettings
{
struct Record
{
    byte data[0x1ac0];
    void* values;

    template<typename T>
    FORCEINLINE T& Field(int offset) { return *reinterpret_cast<T*>(data + offset); }
};
struct RecordArray
{
    Record* data;
    s64 capacity, grow;
    s32 count;
};
struct Allocator
{
    void (**methods)(Allocator*, void*);
};
struct KeyValues
{
    u32 id : 24;
    u32 low : 8;
    u32 pad;
    void* values[3];
    u64 extra;
    union { u32 type; struct { u16 flags; u16 high; }; };
    KeyValues* next;
    KeyValues* children;
    KeyValues* chain;
    void* reserved;
};

struct System
{
    struct Methods
    {
        void* reserved0;
        void* (*Alloc)(System*, size_t);
        void (*Free)(System*, KeyValues*);
        void* reserved3;
        const char* (*Name)(System*, int);
        void* reserved5[5];
        int (*Intern)(System*, int*, const char*, bool);
    }* methods;
};

static_assert(sizeof(KeyValues) == 0x50, "KeyValues layout");

using Callback = void (*)(KeyValues*, const char*);
using Filter = bool (*)(const char*);
extern "C" System g_System_141F105C0;
extern "C" byte* g_FileSystem_14D4ECC48;
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void DestroyKeyValues_140473210(KeyValues*);
extern "C" void Error_140464C60(const char*, ...);
extern "C" bool LoadFile_140473670(KeyValues*, void*, const char*, const char*, Filter);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" bool Filter_1409EEC00(const char*);

static FORCEINLINE KeyValues* Create(const char* name, int& index)
{
    auto* kv = static_cast<KeyValues*>(g_System_141F105C0.methods->Alloc(&g_System_141F105C0, sizeof(KeyValues)));
    if (kv)
    {
        kv->id = 0;
        kv->low = 0;
        kv->type = 0;
        kv->children = nullptr;
        kv->next = nullptr;
        kv->chain = nullptr;
        kv->values[0] = nullptr;
        kv->values[1] = nullptr;
        kv->values[2] = nullptr;
        index = -1;
        int symbol = g_System_141F105C0.methods->Intern(&g_System_141F105C0, &index, name, true);
        kv->id = index;
        kv->low = symbol;
        kv->high = symbol >> 8;
    }
    return kv;
}

static FORCEINLINE void Release(KeyValues* kv)
{
    if (kv)
    {
        DestroyKeyValues_140473210(kv);
        g_System_141F105C0.methods->Free(&g_System_141F105C0, kv);
    }
}

static FORCEINLINE void* FileSystem()
{
    return g_FileSystem_14D4ECC48 ? g_FileSystem_14D4ECC48 + 8 : nullptr;
}

static DECOMP_NOINLINE void LoadSettings_1409EE8B0(const char* type, const char* path, int, Callback callback, bool release)
{
    int index;
    char classes[260];
    Format_14047CBE0(classes, sizeof(classes), "%s/%s", path, "classes.txt");
    KeyValues* list = Create(classes, index);
    if (!LoadFile_140473670(list, FileSystem(), classes, "GAME", nullptr))
        Error_140464C60("Unable to load %s settings file %s", type, classes);
    else if (list)
    {
        for (KeyValues* item = list->children; item; item = item ? item->next : nullptr)
        {
            if (Compare_140466D30(g_System_141F105C0.methods->Name(&g_System_141F105C0, (item->high << 8) | item->low), "import"))
                continue;
            char file[260];
            Format_14047CBE0(file, sizeof(file), "%s/%s", path, GetString_140474AE0(item, nullptr, ""));
            KeyValues* data = Create(file, index);
            if (!LoadFile_140473670(data, FileSystem(), file, "GAME", Filter_1409EEC00))
                Error_140464C60("Failed to load %s settings file '%s'\n", type, file);
            callback(data, file);
            if (release)
                Release(data);
        }
    }
    Release(list);
}

// The class settings loader also serves non-AI import callbacks.
extern "C" __declspec(dllexport) FORCEINLINE void LoadClassSettings(const char* type, const char* path, Callback read, bool cleanup)
{
    LoadSettings_1409EE8B0(type, path, 0, read, cleanup);
}

extern "C" RecordArray g_Settings_16570C5C0;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void ClearRecordArray_140A1D9C0(RecordArray*);
extern "C" void GrowRecords_140A1DA70(RecordArray*, int);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void InitDefaults_1409C6E00(Record*);
extern "C" void ReadSettings_1409C7580(KeyValues*, const char*);

// @decomp va=0x1409c79e0 symbol=InitAISettings_1409C79E0 status=cleaned name=InitAISettings subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitAISettings_1409C79E0()
{
    RecordArray& records = g_Settings_16570C5C0;
    ClearRecordArray_140A1D9C0(&records);
    if (records.grow >= 0)
    {
        if (records.data)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            Record* data = records.data;
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                data = records.data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods[5](allocator, data);
            records.data = nullptr;
        }
        records.capacity = 0;
    }
    int index = records.count;
    GrowRecords_140A1DA70(&records, 1);
    Clear_14119FFD0(records.data + index, 0, sizeof(Record));
    Record& defaults = records.data[records.count - 1];
    defaults.Field<int>(0x960) = 100;
    defaults.Field<float>(0x97c) = 150.f;
    defaults.Field<float>(0x980) = 1000.f;
    defaults.Field<float>(0x984) = 150.f;
    defaults.Field<float>(0x988) = 180.f;
    defaults.Field<float>(0x98c) = 120.f;
    defaults.Field<float>(0x990) = 90.f;
    defaults.Field<float>(0x994) = 150.f;
    defaults.Field<float>(0x998) = 180.f;
    defaults.Field<float>(0x99c) = 120.f;
    defaults.Field<float>(0x9a0) = 90.f;
    defaults.Field<float>(0x9a4) = 150.f;
    defaults.Field<float>(0x9a8) = 180.f;
    defaults.Field<float>(0x9ac) = 120.f;
    defaults.Field<float>(0x9b0) = 90.f;
    defaults.Field<float>(0x968) = -10.f;
    defaults.Field<float>(0xa28) = 15.f;
    defaults.Field<float>(0xa2c) = 15.f;
    defaults.Field<float>(0xa30) = 10.f;
    defaults.Field<float>(0xa34) = 20.f;
    defaults.Field<float>(0xa38) = 10.f;
    defaults.Field<float>(0xa3c) = 20.f;
    defaults.Field<float>(0xa40) = 64.f;
    defaults.Field<bool>(0xc5c) = false;
    defaults.Field<int>(0xd9c) = 0;
    defaults.Field<int>(0xf8c) = 19;
    defaults.Field<int>(0xf90) = 19;
    defaults.Field<u64>(0x14a8) = 0;
    defaults.Field<float>(0x16b0) = 60.f;
    defaults.Field<float>(0x16e8) = 1.f;
    defaults.Field<u16>(0x16fc) = 0;
    defaults.Field<float>(0x17dc) = 60.f;
    defaults.Field<float>(0x17e4) = 120.f;
    defaults.Field<float>(0x17ec) = 1000.f;
    defaults.Field<int>(0x17f0) = 10;
    defaults.Field<float>(0x1ab8) = 180.f;
    InitDefaults_1409C6E00(&defaults);
    LoadClassSettings("AI", "scripts/aisettings", ReadSettings_1409C7580, false);
}
}



