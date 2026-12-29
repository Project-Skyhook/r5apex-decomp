// Queued render command buffer draining (materialsystem).
#include "tier0/platform.h"

// =============================================================================
// 0x1403cae90 (173 B) - Drain queued command chunk list under critical section
// =============================================================================
struct CmdChunk_3cae90
{
    CmdChunk_3cae90* next; // +0x00
    u32 pad08;             // +0x08
    u32 size;              // +0x0c
    u8 data[1];            // +0x10
};

struct CmdQueue_3cae90
{
    struct Vtbl
    {
        void* pad0;
        void (*FreeChunk)(CmdQueue_3cae90*, CmdChunk_3cae90*); // +0x08
    }* vtbl;
    u32 pad08;
    u32 readOffset;         // +0x0c
    CmdChunk_3cae90* head;  // +0x10
    u8 pad18[0x28];
    u8 lock[0x28];          // +0x40
};

typedef u8* (*CmdFunc_3cae90)(u8* args);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

// @decomp va=0x1403cae90 symbol=CmdQueue_Drain_1403CAE90 status=cleaned name=sub_1403cae90 subsys=rendering
extern "C" DECOMP_NOINLINE void CmdQueue_Drain_1403CAE90(CmdQueue_3cae90* self)
{
    while (self->readOffset != self->head->size)
    {
        CmdChunk_3cae90* chunk = self->head;
        u32 off = self->readOffset;
        CmdFunc_3cae90 fn = *reinterpret_cast<CmdFunc_3cae90*>(chunk->data + off);
        u8* end = fn(chunk->data + off + 8);
        EnterCriticalSection(self->lock);
        u32 newOff = static_cast<u32>(end - self->head->data);
        CmdChunk_3cae90* cur = self->head;
        if (newOff < cur->size)
        {
            self->readOffset = newOff;
        }
        else if (cur->next)
        {
            self->head = cur->next;
            self->readOffset = 0;
            self->vtbl->FreeChunk(reinterpret_cast<CmdQueue_3cae90*>(self->vtbl), cur);
        }
        else
        {
            cur->size = 0;
            self->readOffset = 0;
        }
        LeaveCriticalSection(self->lock);
    }
}
