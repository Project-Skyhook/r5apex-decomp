// @decomp-flags /favor:AMD64
#include "tier0/pointer_bits.h"
// @decomp-ltcg
namespace
{
struct TrackedEntity
{
    struct Vtable
    {
        void (*Destroy)(TrackedEntity*, int);
    }* vtable;
    byte reserved08[0xa7];
    byte alternateList;
    byte reservedB0[0x6b8];
    u16 edict;
    byte reserved76A[0x16];
    TrackedEntity* next;
    TrackedEntity* previous;
    TrackedEntity* updateNext;
    TrackedEntity* updatePrevious;
    byte updateFlags;
    byte destroyFlags;
};

struct TrackingLists
{
    byte reserved00[0xa0];
    TrackedEntity* primaryHead;
    TrackedEntity* updateHead;
    TrackedEntity* updateTail;
    TrackedEntity* alternateHead;
};

extern "C" void RemoveClientRenderable_1405C8910(TrackingLists*, u16);
}
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" u8 g_CritSec5C8_164323518[];
extern "C" u8 g_DirtyBase_16434FF20[];
extern "C" u32 g_nDirtyHigh_16434FF50;
extern "C" u32 g_nDirtyMin_16434FF4C;

namespace
{
// @decomp va=0x1405c8870 symbol=Edict_ClearBit_1405C8870 linkage=internal status=cleaned name=Edict_ClearBit subsys=client_entities
static DECOMP_NOINLINE void Edict_ClearBit_1405C8870(void*, u16 edict)
{
    EnterCriticalSection(g_CritSec5C8_164323518);
    *reinterpret_cast<u16*>(g_DirtyBase_16434FF20 + static_cast<size_t>(edict) * 16 + 0x2C40) = 0xFFFF;
    u32 word = edict >> 6;
    u64* bits = reinterpret_cast<u64*>(g_DirtyBase_16434FF20 + 0x38);
    u64 val = bits[word] & ~(1ull << (edict & 0x3F));
    u32 writeIndex;
    _addcarry_u32(0, word, 0, &writeIndex);
    *PointerOps::ThroughCarry(bits + writeIndex) = val;
    if (word == *static_cast<volatile const u32*>(&g_nDirtyHigh_16434FF50) - 1 && val == 0)
    {
        do
        {
            g_nDirtyHigh_16434FF50 = word;
            if (word == 0)
                break;
            --word;
        } while (bits[word] == 0);
    }
    if (g_nDirtyMin_16434FF4C > edict)
        g_nDirtyMin_16434FF4C = edict;
    LeaveCriticalSection(g_CritSec5C8_164323518);
}

}
// @decomp va=0x14072f490 symbol=RemoveTrackedEntity_14072F490 status=cleaned name=RemoveTrackedEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void RemoveTrackedEntity_14072F490(TrackingLists* __restrict self, TrackedEntity* item)
{
    if (item->edict != 0xFFFF)
    {
        RemoveClientRenderable_1405C8910(self, item->edict);
        Edict_ClearBit_1405C8870(self, item->edict);
    }
    item->edict = 0xFFFF;
    if (item->updateFlags & 8)
    {
        if (item->updatePrevious)
            item->updatePrevious->updateNext = item->updateNext;
        else
            self->updateHead = item->updateNext;
        unsigned __int64 itemLateBits;
        _addcarry_u64(0, reinterpret_cast<unsigned __int64>(item), 0, &itemLateBits);
        item = reinterpret_cast<TrackedEntity*>(itemLateBits);
        if (item->updateNext)
            item->updateNext->updatePrevious = item->updatePrevious;
        else
            self->updateTail = item->updatePrevious;
        item->updateFlags &= ~8u;
        item->updateNext = nullptr;
        item->updatePrevious = nullptr;
    }
    if (item->alternateList)
    {
        if (item->previous)
        {
            item->previous->next = item->next;
            if (item->next)
                item->next->previous = item->previous;
        }
        else if (self->alternateHead == item)
        {
            self->alternateHead = item->next;
            if (item->next)
                item->next->previous = nullptr;
        }
    }
    else
    {
        if (item->previous)
        {
            item->previous->next = item->next;
            if (item->next)
                item->next->previous = item->previous;
        }
        else if (self->primaryHead == item)
        {
            self->primaryHead = item->next;
            if (item->next)
                item->next->previous = nullptr;
        }
    }
    item->previous = nullptr;
    item->next = nullptr;
    if (PointerOps::ThroughCarry(item)->destroyFlags & 1)
        item->vtable->Destroy(item, 1);
}
