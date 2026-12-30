#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Memory
{
    struct Methods
    {
        void* slots[2];
        void (*Free)(Memory*, void*);
    }* methods;
};
extern "C" Memory g_KeyValuesMemory_141F105C0;
extern "C" void Destroy_140473210(void*);

struct Position { int x, y; };
struct DropTarget
{
    struct Methods
    {
        void* slots[4];
        void (*Enter)(DropTarget*, int, Position, void*);
        void* reserved[2];
        void* (*Read)(DropTarget*, void*);
    }* methods;
    void* panel;
    void* data;
};
}

// @decomp va=0x140513140 symbol=SurfaceDragEnter status=cleaned name=CSurfaceDragDropTarget::DragEnter subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SurfaceDragEnter(DropTarget* self, void* object, int keys, Position point, void* effect)
{
    void* oldInput = self->data;
    u64 oldBits;
    _addcarry_u64(0, reinterpret_cast<u64>(oldInput), 0, &oldBits);
    void* old = reinterpret_cast<void*>(oldBits);
    if (old)
    {
        Destroy_140473210(old);
        g_KeyValuesMemory_141F105C0.methods->Free(&g_KeyValuesMemory_141F105C0, old);
    }
    self->data = self->methods->Read(self, object);
    self->methods->Enter(self, keys, point, effect);
}
