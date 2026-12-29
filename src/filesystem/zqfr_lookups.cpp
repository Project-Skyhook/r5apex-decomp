// Filesystem: implements DispatchQueuedBoolCall, GetMaterialEntryValues, CreateRegisteredMaterial.
#include "tier0/platform.h"

struct CallbackEntry
{
    bool (*invoke)(byte*, void*, void*, void*, void*);
    int offset;
    bool* result;
    byte* context;
    void* args[4];
};
struct CallbackQueue
{
    void* vtable;
    byte* data;
    unsigned size;
    unsigned cursor;
};
struct MaterialEntry
{
    unsigned key;
    unsigned (*values)[7];
    MaterialEntry* next;
};
extern "C" MaterialEntry* g_MaterialEntries_163F0EA50[];
extern "C" void*** CreateMaterial_1403AB4E0(const char*, bool, int, void*);
extern "C" void RegisterMaterial_1403B20E0(void*, void*);


// @decomp va=0x1403b1d90 symbol=DispatchQueuedBoolCall status=cleaned name=DispatchQueuedBoolCall subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DispatchQueuedBoolCall(CallbackQueue* queue)
{
    auto* entry = reinterpret_cast<CallbackEntry*>(queue->data + queue->cursor);
    bool result = entry->invoke(entry->context + entry->offset, entry->args[0], entry->args[1], entry->args[2], entry->args[3]);
    bool* out = entry->result;
    queue->cursor += sizeof(*entry);
    *out = result;
}

// @decomp va=0x1403bd6a0 symbol=GetMaterialEntryValues status=cleaned name=GetMaterialEntryValues subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void GetMaterialEntryValues(void*, int bucket, unsigned key, unsigned index, unsigned* out)
{
    for (auto* entry = g_MaterialEntries_163F0EA50[bucket]; entry; entry = entry->next)
    {
        if (entry->key == key)
        {
            const auto* values = entry->values[index];
            out[0] = values[0];
            out[1] = values[1];
            out[4] = 0;
            out[2] = values[2];
            out[3] = values[3];
            return;
        }
    }
}

// @decomp va=0x1403bf040 symbol=CreateRegisteredMaterial status=cleaned name=CreateRegisteredMaterial subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CreateRegisteredMaterial(u8* self, const char* name, bool procedural, void* data)
{
    auto material = CreateMaterial_1403AB4E0(name, procedural, 10, data);
    reinterpret_cast<void(*)(void*)>((*material)[12])(material);
    RegisterMaterial_1403B20E0(self + 0x3d0, material);
    return material;
}
