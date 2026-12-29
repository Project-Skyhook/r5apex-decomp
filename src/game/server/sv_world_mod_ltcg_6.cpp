// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqsworld_resizebits.cpp ---
namespace src_m0 {
// Resize the bit vector, preserving its existing bits and clearing newly allocated words.

namespace DynamicBitVector
{
struct Bits
{
    int bitCount;
    int wordCount;
    unsigned small;
    unsigned reserved;
    unsigned* words;
};
struct Heap
{
    struct Table
    {
        void* reserved;
        void* (*Allocate)(Heap*, size_t);
        void* reserved2;
        void* (*Resize)(Heap*, void*, size_t);
        void* reserved3;
        void (*Free)(Heap*, void*);
    }* table;
};
extern "C" Heap* heap_14D40B538;
extern "C" const unsigned masks_1413E77E0[];
extern "C" Heap* GetHeap_140462930();
extern "C" void ReleaseWords_140D27400(Bits*);
extern "C" void AllocateWords_140D27390(Bits*, int);
extern "C" void ClearBytes_14119FFD0(void*, int, size_t);

static FORCEINLINE Heap* Allocator()
{
    Heap* heap = heap_14D40B538;
    if (!heap)
        heap_14D40B538 = heap = GetHeap_140462930();
    return heap;
}
}
using namespace DynamicBitVector;

// @decomp va=0x140d0fff0 symbol=ResizeBitVector_140D0FFF0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResizeBitVector_140D0FFF0(Bits* self, int count)
{
    int words = (count + 31) / 32;
    bool clear = false;
    if (words != self->wordCount)
    {
        if (self->words)
        {
            if (!words)
            {
                ReleaseWords_140D27400(self);
            }
            else if (self->words == &self->small)
            {
                if (words != 1)
                {
                    auto* heap = Allocator();
                    self->words = static_cast<unsigned*>(heap->table->Allocate(heap, static_cast<size_t>(words) * sizeof(unsigned)));
                    *self->words = self->small;
                }
            }
            else if (words == 1)
            {
                self->small = *self->words;
                auto* heap = Allocator();
                heap->table->Free(heap, self->words);
                self->words = &self->small;
            }
            else
            {
                auto* heap = Allocator();
                self->words = static_cast<unsigned*>(heap->table->Resize(heap, self->words, static_cast<size_t>(words) * sizeof(unsigned)));
            }
            int oldBits = self->bitCount;
            if (count >= oldBits)
            {
                unsigned* end = self->words + self->wordCount;
                end[-1] &= masks_1413E77E0[oldBits % 32];
                ClearBytes_14119FFD0(self->words + self->wordCount, 0,
                    static_cast<size_t>(words - self->wordCount) * sizeof(unsigned));
            }
        }
        else
        {
            AllocateWords_140D27390(self, words);
            clear = true;
        }
        self->wordCount = words;
        if (clear && self->words)
            ClearBytes_14119FFD0(self->words, 0, static_cast<size_t>(words) * sizeof(unsigned));
    }
    else if (count >= self->bitCount && self->words)
    {
        unsigned* end = self->words + self->wordCount;
        end[-1] &= masks_1413E77E0[self->bitCount % 32];
    }
    self->bitCount = count;
}
} // namespace src_m0

// --- Merged from zqsworld_transferentity.cpp ---
namespace src_m1 {
namespace EntityTransfer
{
struct Vector { unsigned x, y, z; };
struct Entity
{
    void** methods;
    unsigned handle;
    byte beforeFlags[0x230 - 0xc];
    unsigned flags;
    byte beforeParent[0x310 - 0x234];
    unsigned parent;
    byte beforeMinimum[0x338 - 0x314];
    Vector minimum, maximum;
    byte beforeCollision[0x354 - 0x350];
    byte collision;
    byte beforeOrigin[0x450 - 0x355];
    Vector origin, angles;
    byte beforePass[0x5d8 - 0x468];
    int pass;
    byte saveParent;
};
struct Data
{
    Data* next;
    byte beforeFields[0x5f18 - 8];
    unsigned fieldStart;
    Vector origin, angles;
    byte beforeMinimum[0x5f48 - 0x5f34];
    Vector minimum, maximum;
    byte beforeEnd[0x64f8 - 0x5f60];
    unsigned fieldEnd;
};
struct EntityEntry { Entity* entity; unsigned generation; byte pad[36]; };
struct DataEntry { byte pad[0x10]; Data* data; };
struct Transfer
{
    byte prefix[8];
    DataEntry* table;
    byte beforeHead[0x38 - 0x10];
    Data* head;
    byte beforeMode[0x50 - 0x40];
    int mode;
};

extern "C" EntityEntry handles_14241F1A8[];
extern "C" unsigned short FindTransferIndex_140E5AF70(Transfer*, unsigned*);
extern "C" bool PrepareTransfer_140DE8750(Transfer*, Entity*, Data*, Entity*, void*, int);
extern "C" void RefreshTransform_140D00790(Entity*);
extern "C" bool TransferFields_140DE5B90(Transfer*, Entity*, Data*, unsigned*, unsigned*);

static FORCEINLINE void CopyVector(Vector& destination, const volatile Vector& source)
{
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
}

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    EntityEntry& entry = handles_14241F1A8[static_cast<unsigned short>(handle)];
    Entity* entity;
    if (entry.generation == handle >> 16)
        entity = entry.entity;
    else
        entity = nullptr;
    _ReadWriteBarrier();
    return entity;
}
}

// @decomp va=0x140de84d0 symbol=TransferEntity_140DE84D0 status=cleaned subsys=server_and_world
extern "C" void TransferEntity_140DE84D0(EntityTransfer::Transfer* transfer,
    EntityTransfer::Entity* entity, EntityTransfer::Data* data, EntityTransfer::Entity* root,
    int pass, void* context, int options)
{
    using namespace EntityTransfer;
    const int currentPass = pass;
    entity->pass = currentPass;
    if (root == entity)
        return;

    if (transfer->mode != 12)
    {
        unsigned parentHandle = entity->parent;
        if (parentHandle != ~0u)
        {
            Entity* parent = Resolve(parentHandle);
            while (parent)
            {
                if (parent->saveParent ||
                    reinterpret_cast<bool(*)(Entity*)>(parent->methods[0x2e8 / 8])(parent))
                {
                    if (parent->pass == entity->pass)
                        break;
                    unsigned handle = parent->handle;
                    unsigned index = FindTransferIndex_140E5AF70(transfer, &handle);
                    if (index != 0xffff)
                    {
                        TransferEntity_140DE84D0(transfer, parent, transfer->table[index].data,
                                                root, currentPass, context, options);
                        break;
                    }
                }
                parentHandle = parent->parent;
                if (parentHandle == ~0u)
                    break;
                parent = Resolve(parentHandle);
            }
        }
    }

    if (!PrepareTransfer_140DE8750(transfer, entity, data, root, context, options))
        return;

    if (static_cast<byte>(entity->flags >> 11) & 1)
        RefreshTransform_140D00790(entity);
    CopyVector(data->origin, entity->origin);
    if (static_cast<byte>(entity->flags >> 11) & 1)
        RefreshTransform_140D00790(entity);
    CopyVector(data->angles, entity->angles);
    if (entity->collision != 6)
    {
        CopyVector(data->minimum, entity->minimum);
        CopyVector(data->maximum, entity->maximum);
    }

    if (TransferFields_140DE5B90(transfer, entity, data, &data->fieldStart, &data->fieldEnd))
    {
        data->next = transfer->head;
        transfer->head = data;
    }
}
} // namespace src_m1
