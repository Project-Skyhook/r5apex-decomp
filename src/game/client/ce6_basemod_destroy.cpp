#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModFrame_Destroy.
// ---------------------------------------------------------------------------

namespace {
struct Panel;
struct Child;
struct KeyValues;
struct KeyValuesSystem;
struct Allocator;
struct ChildMethods {
    void* pad00[0x128 / 8];
    void (*Release)(Child*, unsigned int);
};
struct KeyValuesMethods {
    void* pad00[2];
    void (*Free)(KeyValuesSystem*, KeyValues*);
};
struct AllocatorMethods {
    void* pad00[5];
    void (*Free)(Allocator*, void*);
};
struct Child { ChildMethods* methods; };
struct KeyValuesSystem { KeyValuesMethods* methods; };
struct Allocator { AllocatorMethods* methods; };
struct Buffer {
    void* volatile storage;
    int64 capacity;
    int64 growth;
    int size;
};
struct Panel {
    const void* vtable;
    byte pad008[0x3c0 - 8];
    Child* child;
    byte pad3c8[0x438 - 0x3c8];
    Buffer conditions;
    byte pad458[0x6e8 - 0x458];
    KeyValues* settings;
    Buffer actions;
};

extern "C" const byte g_DialogVtable_141485C48[];
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" KeyValuesSystem g_KeyValues_141F105C0;
extern "C" void KeyValues_Destroy_140473210(KeyValues*);
extern "C" void DestroyActions_140950270(Buffer*);
extern "C" void Frame_Destroy_1404A4CD0(Panel*);

static FORCEINLINE void ClearStorage(Buffer& buffer, int64 empty) {
    if (void* data = buffer.storage) {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator) {
            allocator = GetAllocator_140462930();
            data = buffer.storage;
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, data);
        buffer.storage = nullptr;
    }
    buffer.capacity = empty;
}

static FORCEINLINE void DestroyBuffer(Buffer& buffer, int64 empty) {
    buffer.size = static_cast<int>(empty);
    if (buffer.growth >= empty) {
        ClearStorage(buffer, empty);
        if (buffer.growth >= empty) {
            ClearStorage(buffer, empty);
        }
    }
}
}

// @decomp va=0x140927660 symbol=BaseModFrame_Destroy status=cleaned name=BaseModFrame_Destroy subsys=client_entities
extern "C" void BaseModFrame_Destroy(Panel* panel) {
    panel->vtable = g_DialogVtable_141485C48;
    if (Child* child = panel->child) {
        child->methods->Release(child, 1);
    }
    if (KeyValues* settings = panel->settings) {
        KeyValues_Destroy_140473210(settings);
        g_KeyValues_141F105C0.methods->Free(&g_KeyValues_141F105C0, settings);
    }
    Buffer& actions = panel->actions;
    const int64 empty = 0;
    panel->settings = nullptr;
    DestroyActions_140950270(&actions);
    DestroyBuffer(actions, empty);
    DestroyBuffer(panel->conditions, empty);
    Frame_Destroy_1404A4CD0(panel);
}
