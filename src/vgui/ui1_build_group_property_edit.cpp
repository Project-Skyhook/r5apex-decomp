// Source Engine vgui: BuildGroup_ApplyPropertyEdit and BuildGroup_ApplyPropertyEditAndSelect helpers.
#include <new>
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
    void* narrowValue;
    void* wideValue;
    void* data;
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
};

struct Panel
{
    struct Methods
    {
        void* slots[59];
        void (*ApplySettings)(Panel*, KeyValues*);
    }* methods;
};
struct PropertyEdit
{
    byte reserved[8];
    u16 key;
    u16 value;
    byte reserved2[4];
    s64 panelHandle;
};
struct SymbolRecord
{
    byte reserved[8];
    u16 chunk;
    u16 offset;
};
struct SymbolChunk
{
    byte header[0x12];
};

extern "C" SymbolRecord* g_SymbolRecords_141F0A408;
extern "C" SymbolChunk** g_SymbolChunks_141F0A440;
extern "C" Panel* FindEditPanel_140488240(void*, PropertyEdit*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void KeyValues_SetString_140474FD0(KeyValues*, const char*);
extern "C" void KeyValues_Destroy_140473210(void*);

static FORCEINLINE const char* Resolve(const SymbolRecord* symbols, SymbolChunk* const* chunks, u16 index)
{
    if (index == 0xffff)
        return "";
    const auto& record = symbols[index];
    return reinterpret_cast<const char*>(chunks[record.chunk]) + (sizeof(SymbolChunk) + record.offset);
}
template <int Slot, typename Result, typename Receiver, typename... Args>
FORCEINLINE Result Invoke(Receiver* receiver, Args... args)
{
    using Method = Result (*)(Receiver*, Args...);
    return reinterpret_cast<Method>((*reinterpret_cast<void***>(receiver))[Slot])(receiver, args...);
}
struct VGui;
struct PanelManager;
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];

static FORCEINLINE Panel* ResolveTarget(s64 handle)
{
    if (handle != -1)
    {
        auto ptr = Invoke<19, void*>(g_VGui_14D40B3C0, handle);
        if (ptr)
            return Invoke<78, Panel*>(g_PanelManager_14D40B358, ptr, g_Module_167F4FAF0);
    }
    return nullptr;
}

static FORCEINLINE void ApplyPropertyEdit(void* group, PropertyEdit* edit)
{
    auto panel = FindEditPanel_140488240(group, edit);
    if (!panel)
        return;
    void* memory = KeyValues::operator new(sizeof(KeyValues));
    KeyValues* data;
    if (memory)
    {
        const char* key = Resolve(g_SymbolRecords_141F0A408, g_SymbolChunks_141F0A440, edit->key);
        data = ::new (memory) KeyValues(key);
    }
    else
        data = nullptr;

    auto chunks = g_SymbolChunks_141F0A440;
    auto symbols = g_SymbolRecords_141F0A408;
    const char* value = Resolve(symbols, chunks, edit->value);
    const char* key = Resolve(symbols, chunks, edit->key);
    auto field = FindKey_1404744E0(data, key, true);
    if (field)
        KeyValues_SetString_140474FD0(field, value);
    panel->methods->ApplySettings(panel, data);
    if (data)
    {
        KeyValues_Destroy_140473210(data);
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, data);
    }
}

}

// @decomp va=0x1404885f0 symbol=BuildGroup_ApplyPropertyEdit_1404885F0 status=cleaned name=BuildGroup_ApplyPropertyEdit subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildGroup_ApplyPropertyEdit_1404885F0(void* group, PropertyEdit* edit)
{
    ApplyPropertyEdit(group, edit);
}

// @decomp va=0x1404883c0 symbol=BuildGroup_ApplyPropertyEditAndSelect_1404883C0 status=cleaned name=BuildGroup_ApplyPropertyEditAndSelect subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildGroup_ApplyPropertyEditAndSelect_1404883C0(void* group, PropertyEdit* edit)
{
    if (!ResolveTarget(edit->panelHandle))
        Invoke<46, void>(group);
    ApplyPropertyEdit(group, edit);
}
