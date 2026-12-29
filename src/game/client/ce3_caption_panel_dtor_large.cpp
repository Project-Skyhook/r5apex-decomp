#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyCaptionPanel, DestroyHudElement.
// ---------------------------------------------------------------------------

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct Storage
{
    void* pad00;
    void* memory;
    int64_t capacity;
    int64_t growSize;
};
struct Tree
{
    Storage storage;
    byte pad20[8];
    int root;
    int last;
};
struct CaptionPanel
{
    void* primary;
    byte pad08[0x48];
    void* panel;
    byte pad58[0x288];
    Tree firstTree;
    Storage entries;
    int entryCount;
    byte pad334[0xc4];
    Tree secondTree;
};

static_assert(offsetof(CaptionPanel, firstTree) == 0x2e0, "");
static_assert(offsetof(CaptionPanel, entries) == 0x310, "");
static_assert(offsetof(CaptionPanel, secondTree) == 0x3f8, "");

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" char g_CaptionPrimaryVTable_1413F6F38;
extern "C" char g_CaptionPanelVTable_1413FFF58;
extern "C" void ClearCaptionTree_14070AD40(Tree*);
extern "C" void FreeCaptionTreeValues_14070FDB0(Tree*);
extern "C" void ResetCaptionTree_14070FF50(Tree*);
extern "C" void DestroyVGuiPanel_1404C3050(void*);
extern "C" void DestroyHudElement_1406F0B70(CaptionPanel*);

FORCEINLINE void PurgeStorage(Storage* storage)
{
    if (storage->memory) {
        auto* allocator = g_Allocator_14D40B538;
        void* memory = storage->memory;
        if (!allocator) {
            allocator = GetAllocator_140462930();
            memory = storage->memory;
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, memory);
        storage->memory = nullptr;
    }
    storage->capacity = 0;
}
}

// @decomp va=0x1406f6410 symbol=DestroyCaptionPanel_1406F6410 status=cleaned name=DestroyCaptionPanel subsys=client_entities
extern "C" void DestroyCaptionPanel_1406F6410(CaptionPanel* panel)
{
    panel->primary = &g_CaptionPrimaryVTable_1413F6F38;
    panel->panel = &g_CaptionPanelVTable_1413FFF58;
    auto* firstTree = &panel->firstTree;
    ClearCaptionTree_14070AD40(firstTree);
    auto* secondTree = &panel->secondTree;
    FreeCaptionTreeValues_14070FDB0(secondTree);
    ResetCaptionTree_14070FF50(secondTree);
    ResetCaptionTree_14070FF50(secondTree);
    if (secondTree->storage.growSize >= 0)
        PurgeStorage(&secondTree->storage);
    panel->entryCount = 0;
    if (panel->entries.growSize >= 0) {
        PurgeStorage(&panel->entries);
        _ReadWriteBarrier();
        if (panel->entries.growSize >= 0)
            PurgeStorage(&panel->entries);
    }

    ClearCaptionTree_14070AD40(firstTree);
    firstTree->root = -1;
    if (firstTree->storage.growSize >= 0)
        PurgeStorage(&firstTree->storage);
    firstTree->last = -1;
    _ReadWriteBarrier();
    if (firstTree->storage.growSize >= 0)
        PurgeStorage(&firstTree->storage);
    DestroyVGuiPanel_1404C3050(&panel->panel);
    return DestroyHudElement_1406F0B70(panel);
}

namespace
{
struct HudElement
{
    void* methods;
    byte pad08[0x18];
    bool registered;
    byte pad21[7];
    void* items;
    int64_t capacity;
    int64_t growSize;
    int count;
};
struct Registrations
{
    void** entries;
    char pad08[0x10];
    int count;
};
extern "C" Registrations g_HudElements_1422CAE20;
extern "C" Registrations g_HudPanels_1422CAE40;
extern "C" char g_HudElementVTable_1413FEDD0;
extern "C" char g_HudElementType_14288AAF0;
extern "C" char g_PanelType_1428825B0;
extern "C" void* RuntimeCast_14119FA5C(HudElement*, int, const void*, const void*, int);
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

template <bool FirstList>
FORCEINLINE void RemoveRegistration(Registrations& registrations, const void* target)
{
    int count = registrations.count;
    int index = 0;
    if (count > 0) {
        auto** entries = registrations.entries;
        size_t offset = FirstList ? static_cast<unsigned>(index) : 0;
        do {
            const uintptr_t address = _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)) + reinterpret_cast<uintptr_t>(entries);
            if (*reinterpret_cast<void**>(address) == target) {
                if (index != -1) {
                    const int64_t remaining = count - index - 1;
                    if (remaining > 0) {
                        MoveBytes_14119E100(entries + index, entries + (index + 1), remaining * sizeof(void*));
                        count = registrations.count;
                    }
                    registrations.count = count - 1;
                }
                break;
            }
            ++index;
            if (FirstList)
                offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)) + sizeof(void*);
            else
                offset += sizeof(void*);
        } while (index < count);
    }
}
}

// @decomp va=0x1406f0b70 symbol=DestroyHudElement_1406F0B70 status=cleaned name=DestroyHudElement subsys=client_entities
extern "C" void DestroyHudElement_1406F0B70(CaptionPanel* panel)
{
    auto* hud = reinterpret_cast<HudElement*>(panel);
    hud->methods = &g_HudElementVTable_1413FEDD0;
    if (hud->registered) {
        RemoveRegistration<true>(g_HudElements_1422CAE20, hud);
        auto* ownPanel = RuntimeCast_14119FA5C(hud, 0, &g_HudElementType_14288AAF0, &g_PanelType_1428825B0, 0);
        RemoveRegistration<false>(g_HudPanels_1422CAE40, ownPanel);
    }
    hud->count = 0;
    auto* storage = reinterpret_cast<Storage*>(reinterpret_cast<byte*>(hud) + 0x20);
    if (hud->growSize >= 0) {
        PurgeStorage(storage);
        _ReadWriteBarrier();
        if (hud->growSize >= 0)
            PurgeStorage(storage);
    }
}
