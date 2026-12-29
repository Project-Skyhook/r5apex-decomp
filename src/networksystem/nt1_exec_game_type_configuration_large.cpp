// Source Engine networksystem: ExecGameTypeConfiguration implementation.
#include "tier0/platform.h"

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
    KeyValues* child;
    KeyValues* sibling;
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
        sibling = nullptr;
        child = nullptr;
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
extern "C" void SetString_140474FD0(KeyValues*, const char*);
extern "C" int ReadInteger_1411ADD80(const char*);
extern "C" int ReadWideInteger_1411ADD54(const wchar_t*);
extern "C" void ClearKeyValues_140473210(KeyValues*);
extern "C" void UpdateSlots_140312870(void*, int);

FORCEINLINE KeyValues::~KeyValues()
{
    ClearKeyValues_140473210(this);
}

struct ServerDLL
{
    struct Methods
    {
        void* reserved[0xc8 / sizeof(void*)];
        void (*Apply)(ServerDLL*, KeyValues*);
    }* methods;
};

struct CommandList
{
    struct Methods
    {
        void* reserved[0xb8 / sizeof(void*)];
        void (*Add)(CommandList*, const char*);
        void* padC0;
        void (*Run)(CommandList*);
    }* methods;
};

extern "C" ServerDLL* g_ServerDLL_141732048;
extern "C" CommandList g_CommandList_141732B48;
}

// @decomp va=0x140312bd0 symbol=ExecGameTypeConfiguration_140312BD0 status=cleaned name=ExecGameTypeConfiguration subsys=network
extern "C" DECOMP_NOINLINE void ExecGameTypeConfiguration_140312BD0(void* session, const char* map)
{
    auto* settings = new KeyValues("::ExecGameTypeCfg");
    if (auto* mapName = FindKey_1404744E0(settings, "map/mapname", true))
        SetString_140474FD0(mapName, map);
    g_ServerDLL_141732048->methods->Apply(g_ServerDLL_141732048, settings);

    if (const auto* numSlots = FindKey_1404744E0(settings, "members/numSlots", false))
    {
        int slots = 0;
        switch (static_cast<s8>(numSlots->type))
        {
            case 1:
                slots = ReadInteger_1411ADD80(numSlots->narrowValue);
                break;
            case 3:
                slots = static_cast<int>(numSlots->real);
                break;
            case 5:
                slots = ReadWideInteger_1411ADD54(numSlots->wideValue);
                break;
            case 7:
                break;
            default:
                slots = numSlots->integer;
                break;
        }
        if (slots >= 0)
        {
            UpdateSlots_140312870(session, slots);
            g_CommandList_141732B48.methods->Add(&g_CommandList_141732B48, "exec spmp.cfg\n");
            g_CommandList_141732B48.methods->Run(&g_CommandList_141732B48);
        }
    }
    delete settings;
}


